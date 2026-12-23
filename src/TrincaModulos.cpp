#include "Trincabot.h"
#include "TrincaInterno.h"
#include <math.h>
using trinca::escribir1;

// ---------------------------------------------------------------- salidas
void TrincaLed::escribir(bool v) {
  _v = v;
  digitalWrite(_pin, v != _bajo ? HIGH : LOW);
  if (!_listo) {
    pinMode(_pin, OUTPUT);
    digitalWrite(_pin, v != _bajo ? HIGH : LOW);
    _listo = true;
  }
}

void TrincaBuzzer::tono(unsigned int f, unsigned long ms) {
  if (!_listo) _listo = trinca::pwm(_pin, trinca::CANAL_BUZZER, 2000, 10);
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  const uint8_t q = _pin;
#else
  const uint8_t q = trinca::CANAL_BUZZER;
#endif
  if (f) ledcWriteTone(q, f);
  delay(ms);
  ledcWriteTone(q, 0);
}
void TrincaBuzzer::silencio() { tono(0, 0); }
unsigned int TrincaBuzzer::frecuencia(const char *n, int octava) {
  static const char *const N[] = {"do", "do#", "re", "re#", "mi", "fa", "fa#", "sol", "sol#", "la", "la#", "si"};
  for (int i = 0; i < 12; i++)
    if (n && !strcasecmp(n, N[i])) return lroundf(440.0f * powf(2, (i - 9) / 12.0f + octava - 4));
  return 0;
}
void TrincaBuzzer::nota(const char *n, unsigned long ms, int octava) {
  tono(frecuencia(n, octava), ms * 9 / 10);
  delay(ms / 10);
}
void TrincaBuzzer::inicio() { nota("do", 110), nota("mi", 110), nota("sol", 180); }
void TrincaBuzzer::bien() { nota("sol", 100), nota("do", 200, 6); }
void TrincaBuzzer::error() { nota("mi", 180, 4), nota("do", 320, 4); }
void TrincaBuzzer::alegria() {
  static const char *const N[] = {"mi", "mi", "fa", "sol", "sol", "fa", "mi", "re", "do", "do", "re", "mi", "mi", "re", "re"};
  static const uint16_t D[] = {300, 300, 300, 300, 300, 300, 300, 300, 300, 300, 300, 300, 450, 150, 600};
  for (int i = 0; i < 15; i++) nota(N[i], D[i]);
}

bool TrincaServos16::iniciar() {
  // dormir, 50 Hz, despertar
  _listo = escribir1(_dir, 0x00, 0x10) && escribir1(_dir, 0xFE, 121) && escribir1(_dir, 0x00, 0x20);
  delay(5);
  return _listo;
}
bool TrincaServos16::escribir(uint8_t n, uint16_t v) {
  if (n < 1 || n > 16 || (!_listo && !iniciar())) return false;
  uint8_t d[5] = {(uint8_t)(0x06 + 4 * (n - 1)), 0, 0, (uint8_t)v, (uint8_t)(v >> 8)};
  return trinca::escribir(_dir, d, 5);
}
bool TrincaServos16::angulo(uint8_t n, int g) {
  g = constrain(g, 0, 180);
  return escribir(n, (500 + 2000L * g / 180) * 4096 / 20000);
}
void TrincaServos16::soltar(uint8_t n) { escribir(n, 0x1000); }

// ------------------------------------------------------------------ TM1637
void TrincaNumeros::digitos(int v, uint8_t s[4]) {
  static const uint8_t S[] = {0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x07, 0x7F, 0x6F};
  v = constrain(v, -999, 9999);
  bool neg = v < 0;
  if (neg) v = -v;
  for (int i = 3; i >= 0; i--) {
    if (v || i == 3) {
      s[i] = S[v % 10];
      v /= 10;
    } else {
      s[i] = neg ? 0x40 : 0;
      neg = false;
    }
  }
}
void TrincaNumeros::inicio() {
  digitalWrite(_dio, HIGH), digitalWrite(_clk, HIGH);
  delayMicroseconds(5);
  digitalWrite(_dio, LOW);
  delayMicroseconds(5);
}
void TrincaNumeros::fin() {
  digitalWrite(_clk, LOW), digitalWrite(_dio, LOW);
  delayMicroseconds(5);
  digitalWrite(_clk, HIGH);
  delayMicroseconds(5);
  digitalWrite(_dio, HIGH);
  delayMicroseconds(5);
}
void TrincaNumeros::byteDe(uint8_t v) {
  for (int i = 0; i < 9; i++) {  // 8 bits y el de respuesta
    digitalWrite(_clk, LOW);
    digitalWrite(_dio, i < 8 ? v >> i & 1 : HIGH);
    delayMicroseconds(5);
    digitalWrite(_clk, HIGH);
    delayMicroseconds(5);
  }
}
void TrincaNumeros::enviar(const uint8_t s[4]) {
  pinMode(_clk, OUTPUT_OPEN_DRAIN | PULLUP);
  pinMode(_dio, OUTPUT_OPEN_DRAIN | PULLUP);
  inicio(), byteDe(0x40), fin();
  inicio(), byteDe(0xC0);
  for (int i = 0; i < 4; i++) byteDe(s[i]);
  fin();
  inicio(), byteDe(0x88 | _brillo), fin();
}
void TrincaNumeros::mostrar(int v) {
  uint8_t s[4];
  digitos(v, s);
  enviar(s);
}
void TrincaNumeros::hora(int h, int m) {
  uint8_t a[4], b[4];
  digitos(1000 + constrain(h, 0, 99), a), digitos(1000 + constrain(m, 0, 99), b);
  uint8_t s[4] = {a[2], (uint8_t)(a[3] | 0x80), b[2], b[3]};
  enviar(s);
}
void TrincaNumeros::borrar() {
  const uint8_t s[4] = {0, 0, 0, 0};
  enviar(s);
}

// --------------------------------------------------------------- entradas
void TrincaJoystick::calibrar() {
  long a = 0, b = 0;
  for (int i = 0; i < 32; i++) a += analogRead(_x), b += analogRead(_y), delay(2);
  _cx = constrain(a / 32, 500, 3500), _cy = constrain(b / 32, 500, 3500);
}
int TrincaJoystick::leer(uint8_t pin, int c) {
  int v = analogRead(pin) - c;
  v = v > 0 ? v * 100L / (4095 - c) : v * 100L / c;
  return abs(v) < 8 ? 0 : constrain(v, -100, 100);
}
int TrincaJoystick::x() { return leer(_x, _cx); }
int TrincaJoystick::y() { return leer(_y, _cy); }
bool TrincaJoystick::presionado() {
  if (_b < 0) return false;
  pinMode(_b, INPUT_PULLUP);
  return !digitalRead(_b);
}

void IRAM_ATTR TrincaEncoder::contar(void *p) {
  TrincaEncoder *y = (TrincaEncoder *)p;
  y->_n = y->_n + (y->_b >= 0 && digitalRead(y->_b) ? -1 : 1);
}
void TrincaEncoder::iniciar() {
  if (_listo) return;
  _listo = true;
  pinMode(_a, _a < 34 ? INPUT_PULLUP : INPUT);
  if (_b >= 0) pinMode(_b, _b < 34 ? INPUT_PULLUP : INPUT);
  attachInterruptArg(digitalPinToInterrupt(_a), contar, this, RISING);
}
long TrincaEncoder::pulsos() {
  iniciar();
  return _n;
}
void TrincaEncoder::reiniciar() {
  iniciar();
  _n = 0;
}

// Tiempo entre dos bajadas: 13,5 ms inicio, 11,25 ms repetición, 1,12 ms = 0, 2,25 ms = 1
void IRAM_ATTR TrincaRemoto::pulso(uint32_t us) {
  if (us > 12500 && us < 14500) {
    _n = 0;
    _datos = 0;
  } else if (us > 10500 && us < 12000) {
    if (_codigo) _nueva = true;
    _n = -1;
  } else if (_n >= 0 && us > 800 && us < 2800) {
    _datos = _datos >> 1 | (us > 1700 ? 0x80000000u : 0);
    _n = _n + 1;
    if (_n == 32) {
      uint8_t c = _datos >> 16, i = _datos >> 24;
      if ((uint8_t)(c ^ i) == 0xFF) {
        _codigo = c;
        _nueva = true;
      }
      _n = -1;
    }
  } else _n = -1;
}
void IRAM_ATTR TrincaRemoto::cambio(void *p) {
  TrincaRemoto *y = (TrincaRemoto *)p;
  uint32_t t = micros();
  y->pulso(t - y->_antes);
  y->_antes = t;
}
void TrincaRemoto::iniciar() {
  if (_listo) return;
  _listo = true;
  pinMode(_pin, _pin < 34 ? INPUT_PULLUP : INPUT);
  attachInterruptArg(digitalPinToInterrupt(_pin), cambio, this, FALLING);
}
bool TrincaRemoto::hayTecla() {
  iniciar();
  if (!_nueva) return false;
  _nueva = false;
  _tecla = _codigo;
  return true;
}

// ------------------------------------------------------------------- láser
bool TrincaLaser::iniciar() {
  trinca::i2c();
  _s.setTimeout(100);
  _listo = _s.init();
  if (_listo) _s.startContinuous();
  else Serial.println("Trincabot: no encuentro el laser VL53L0X en el puerto I2C.");
  return _listo;
}
float TrincaLaser::cm() {
  if (!_listo && !iniciar()) return -1;
  uint16_t mm = _s.readRangeContinuousMillimeters();
  if (_s.timeoutOccurred()) {
    _listo = false;
    return -1;
  }
  return mm > 2000 ? -1 : mm / 10.0f;
}

float TrincaLux::lux() {
  if (!_listo) {
    uint8_t c = 0x10;  // lectura continua de alta resolución
    if (!trinca::escribir(_dir, &c, 1)) return -1;
    _listo = true;
    delay(180);
  }
  if (Wire.requestFrom((uint8_t)_dir, (uint8_t)2) != 2) {
    _listo = false;
    return -1;
  }
  uint16_t v = Wire.read() << 8;
  v |= Wire.read();
  return v / 1.2f;
}

// --------------------------------------------------------- BMP280 y BME280
bool TrincaPresion::iniciar() {
  uint8_t id = 0, d[24];
  auto hay = [&]() { return trinca::leer(_dir, 0xD0, &id, 1) && (id == 0x58 || id == 0x60); };
  if (!hay()) {
    _dir ^= 1;  // la otra dirección: 0x76 o 0x77
    if (!hay()) {
      _dir ^= 1;
      return false;
    }
  }
  _bme = id == 0x60;
  if (!trinca::leer(_dir, 0x88, d, 24)) return false;
  auto w = [&](int i) { return (uint16_t)(d[i] | d[i + 1] << 8); };
  calT1 = w(0), calT[0] = w(2), calT[1] = w(4), calP1 = w(6);
  for (int i = 0; i < 8; i++) calP[i] = w(8 + 2 * i);
  if (_bme) {
    uint8_t h[7];
    if (!trinca::leer(_dir, 0xA1, &calH1, 1) || !trinca::leer(_dir, 0xE1, h, 7)) return false;
    calH2 = h[0] | h[1] << 8, calH3 = h[2];
    calH4 = (int8_t)h[3] * 16 | (h[4] & 15), calH5 = (int8_t)h[5] * 16 | h[4] >> 4, calH6 = h[6];
    escribir1(_dir, 0xF2, 0x01);
  }
  _listo = escribir1(_dir, 0xF5, 0x10) && escribir1(_dir, 0xF4, 0x57);
  delay(60);
  return _listo;
}
void TrincaPresion::calcular(int32_t t, int32_t p, int32_t h) {
  double a = (t / 16384.0 - calT1 / 1024.0) * calT[0], b = t / 131072.0 - calT1 / 8192.0;
  double f = a + b * b * calT[1];
  _t = f / 5120.0;
  a = f / 2 - 64000.0;
  b = a * a * calP[4] / 32768.0 + a * calP[3] * 2.0;
  b = b / 4 + calP[2] * 65536.0;
  a = (1 + (calP[1] * a * a / 524288.0 + calP[0] * a) / 524288.0 / 32768.0) * calP1;
  _p = NAN;
  if (a > 0) {
    double q = (1048576.0 - p - b / 4096.0) * 6250.0 / a;
    _p = (q + (calP[7] * q * q / 2147483648.0 + q * calP[6] / 32768.0 + calP[5]) / 16.0) / 100.0;
  }
  _h = NAN;
  if (_bme) {
    double v = f - 76800.0;
    v = (h - (calH4 * 64.0 + calH5 / 16384.0 * v)) * (calH2 / 65536.0 * (1 + calH6 / 67108864.0 * v * (1 + calH3 / 67108864.0 * v)));
    v *= 1 - calH1 * v / 524288.0;
    _h = v < 0 ? 0 : v > 100 ? 100 : v;
  }
}
bool TrincaPresion::leer() {
  uint8_t d[8] = {0};
  if ((!_listo && !iniciar()) || !trinca::leer(_dir, 0xF7, d, _bme ? 8 : 6)) {
    _listo = false;
    _t = _p = _h = NAN;
    return false;
  }
  calcular((int32_t)d[3] << 12 | d[4] << 4 | d[5] >> 4, (int32_t)d[0] << 12 | d[1] << 4 | d[2] >> 4, d[6] << 8 | d[7]);
  return true;
}
float TrincaPresion::temperatura() { return leer() ? _t : NAN; }
float TrincaPresion::presion() { return leer() ? _p : NAN; }
float TrincaPresion::humedad() { return leer() ? _h : NAN; }
float TrincaPresion::altura(float n) { return leer() ? 44330.0f * (1 - powf(_p / n, 0.1903f)) : NAN; }

// ----------------------------------------------------------------- brújula
bool TrincaBrujula::iniciar() {
  if (escribir1(0x0D, 0x0B, 0x01) && escribir1(0x0D, 0x09, 0x1D)) _dir = 0x0D;
  else if (escribir1(0x1E, 0x00, 0x70) && escribir1(0x1E, 0x01, 0x20) && escribir1(0x1E, 0x02, 0x00)) _dir = 0x1E;
  else _dir = 0;
  if (_dir) delay(20);
  return _dir;
}
bool TrincaBrujula::leer() {
  if (!_dir && !iniciar()) return false;
  uint8_t d[6];
  if (!trinca::leer(_dir, _dir == 0x0D ? 0x00 : 0x03, d, 6)) {
    _dir = 0;
    return false;
  }
  if (_dir == 0x0D) x = (int16_t)(d[1] << 8 | d[0]), y = (int16_t)(d[3] << 8 | d[2]), z = (int16_t)(d[5] << 8 | d[4]);
  else x = (int16_t)(d[0] << 8 | d[1]), z = (int16_t)(d[2] << 8 | d[3]), y = (int16_t)(d[4] << 8 | d[5]);
  return true;
}
float TrincaBrujula::grados() {
  if (!leer()) return NAN;
  float g = atan2f(y - _oy, x - _ox) * 57.2958f;
  return g < 0 ? g + 360 : g;
}
void TrincaBrujula::calibrar(unsigned long ms) {
  int a = 32767, b = -32768, c = 32767, d = -32768;
  for (unsigned long t = millis(); millis() - t < ms; delay(20))
    if (leer()) {
      if (x < a) a = x;
      if (x > b) b = x;
      if (y < c) c = y;
      if (y > d) d = y;
    }
  if (b > a && d > c) _ox = (a + b) / 2.0f, _oy = (c + d) / 2.0f;
}

// ------------------------------------------------------------------ INA219
bool TrincaCorriente::leer(uint8_t r, int16_t &v) {
  uint8_t d[2];
  if (!trinca::leer(_dir, r, d, 2)) return false;
  v = d[0] << 8 | d[1];
  return true;
}
float TrincaCorriente::voltios() {
  int16_t v;
  return leer(2, v) ? ((uint16_t)v >> 3) * 0.004f : NAN;
}
float TrincaCorriente::miliamperios() {
  int16_t v;  // 10 uV por paso sobre 0,1 ohmios
  return leer(1, v) ? v * 0.1f : NAN;
}

// ------------------------------------------------------------------- HX711
bool TrincaBalanza::leer(long &r, int veces) {
  static portMUX_TYPE mux = portMUX_INITIALIZER_UNLOCKED;
  pinMode(_sck, OUTPUT);
  pinMode(_dt, INPUT);
  digitalWrite(_sck, LOW);
  long suma = 0;
  for (int k = 0; k < veces; k++) {
    unsigned long t = millis();
    while (digitalRead(_dt)) {
      if (millis() - t > 300) return false;
      delay(1);
    }
    uint32_t v = 0;
    portENTER_CRITICAL(&mux);
    for (int i = 0; i < 25; i++) {
      digitalWrite(_sck, HIGH);
      delayMicroseconds(1);
      if (i < 24) v = v << 1 | digitalRead(_dt);
      digitalWrite(_sck, LOW);
      delayMicroseconds(1);
    }
    portEXIT_CRITICAL(&mux);
    suma += (int32_t)(v << 8) >> 8;
  }
  r = suma / veces;
  return true;
}
bool TrincaBalanza::ponerCero() { return leer(_cero, 10); }
bool TrincaBalanza::calibrar(float g) {
  long v;
  if (g <= 0 || !leer(v, 10) || v == _cero) return false;
  _f = (v - _cero) / g;
  Serial.printf("Trincabot: factor de la balanza = %.3f\n", _f);
  return true;
}
float TrincaBalanza::gramos() {
  long v;
  return leer(v) ? (v - _cero) / _f : NAN;
}
