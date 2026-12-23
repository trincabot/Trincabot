#include "Trincabot.h"
#include "TrincaInterno.h"
#include <math.h>

int TrincaAnalogico::porcentaje() { return (leer() * 100L + 2047) / 4095; }

bool TrincaDigital::detecta() {
  if (!_listo) {
    // 34, 35, 36 y 39 no tienen resistencia interna (la V4 ya trae una de 10k)
    pinMode(_pin, _bajo && _pin < 34 ? INPUT_PULLUP : INPUT);
    _listo = true;
    delayMicroseconds(50);
  }
  return digitalRead(_pin) == (_bajo ? LOW : HIGH);
}

float TrincaUltrasonico::cm() {
  if (!_listo) {
    pinMode(_t, OUTPUT);
    pinMode(_e, INPUT);
    _listo = true;
  }
  digitalWrite(_t, LOW);
  delayMicroseconds(3);
  digitalWrite(_t, HIGH);
  delayMicroseconds(10);
  digitalWrite(_t, LOW);
  unsigned long us = pulseIn(_e, HIGH, 25000);  // unos 4 metros
  return us ? us * 0.0343f / 2 : -1;
}

// ------------------------------------------------------------------- línea
void TrincaLinea::reiniciar() {
  for (int i = 0; i < 8; i++) _vmin[i] = 0, _vmax[i] = 4095;
}
void TrincaLinea::calibrar(unsigned long ms) {
  uint16_t a[8], b[8];
  for (int i = 0; i < 8; i++) a[i] = 4095, b[i] = 0;
  unsigned long t = millis();
  do {
    for (int i = 0; i < _n; i++) {
      uint16_t v = analogRead(_pin[i]);
      if (v < a[i]) a[i] = v;
      if (v > b[i]) b[i] = v;
    }
    delay(2);
  } while (millis() - t < ms);
  for (int i = 0; i < _n; i++)
    if (b[i] > a[i] + 200) _vmin[i] = a[i], _vmax[i] = b[i];  // si no vio contraste, deja lo anterior
}
int TrincaLinea::leer(uint8_t n) {
  if (n < 1 || n > _n) return 0;
  n--;
  int v = analogRead(_pin[n]);
  v = constrain((v - _vmin[n]) * 100L / (_vmax[n] - _vmin[n]), 0L, 100L);
  return _inv != _blanca ? 100 - v : v;
}
int TrincaLinea::posicion() {
  long suma = 0, peso = 0;
  int mayor = 0;
  for (int i = 0; i < _n; i++) {
    int v = leer(i + 1);
    if (v > mayor) mayor = v;
    if (v < 15) continue;
    peso += v;
    suma += (long)v * (_n > 1 ? i * 200 / (_n - 1) - 100 : 0);
  }
  _perdida = mayor < 30;
  if (_perdida) return _pos < 0 ? -100 : _pos > 0 ? 100 : 0;  // recuerda por qué lado salió
  return _pos = suma / peso;
}

// --------------------------------------------------------------------- DHT
bool TrincaDHT::decodificar(const uint8_t d[5], uint8_t tipo, float &t, float &h) {
  if ((uint8_t)(d[0] + d[1] + d[2] + d[3]) != d[4]) return false;
  if (tipo == 11) {
    h = d[0] + d[1] * 0.1f;
    t = d[2] + (d[3] & 0x7F) * 0.1f;
    if (d[3] & 0x80) t = -t;
  } else {
    h = (d[0] << 8 | d[1]) * 0.1f;
    t = ((d[2] & 0x7F) << 8 | d[3]) * 0.1f;
    if (d[2] & 0x80) t = -t;
  }
  return true;
}
bool TrincaDHT::leer() {
  if (_leido && millis() - _cuando < 2000) return _ok;  // el sensor necesita 2 s entre lecturas
  _leido = true;
  _cuando = millis();
  _ok = false;
  uint8_t d[5] = {0};
  static portMUX_TYPE mux = portMUX_INITIALIZER_UNLOCKED;
  pinMode(_pin, OUTPUT);
  digitalWrite(_pin, LOW);
  delay(_tipo == 11 ? 20 : 2);
  bool bien = true;
  auto espera = [&](int nivel, uint32_t max) -> uint32_t {
    uint32_t t = micros();
    while (digitalRead(_pin) == nivel)
      if (micros() - t > max) {
        bien = false;
        return 0;
      }
    return micros() - t;
  };
  pinMode(_pin, INPUT_PULLUP);
  portENTER_CRITICAL(&mux);
  delayMicroseconds(5);
  espera(HIGH, 80);
  if (bien) espera(LOW, 120);
  if (bien) espera(HIGH, 120);
  for (int i = 0; i < 40 && bien; i++) {
    uint32_t bajo = espera(LOW, 90);
    if (!bien) break;
    uint32_t alto = espera(HIGH, 110);
    d[i / 8] = d[i / 8] << 1 | (alto > bajo);
  }
  portEXIT_CRITICAL(&mux);
  if (bien) _ok = decodificar(d, _tipo, _temp, _hum);
  return _ok;
}

// ----------------------------------------------------------------- DS18B20
static portMUX_TYPE muxUno = portMUX_INITIALIZER_UNLOCKED;
bool TrincaTermometro::reiniciar() {
  pinMode(_pin, INPUT_PULLUP);
  pinMode(_pin, OUTPUT_OPEN_DRAIN | PULLUP);
  digitalWrite(_pin, LOW);
  delayMicroseconds(480);
  portENTER_CRITICAL(&muxUno);
  digitalWrite(_pin, HIGH);
  delayMicroseconds(70);
  bool hay = !digitalRead(_pin);
  portEXIT_CRITICAL(&muxUno);
  delayMicroseconds(410);
  return hay;
}
void TrincaTermometro::ponerBit(bool v) {
  portENTER_CRITICAL(&muxUno);
  digitalWrite(_pin, LOW);
  delayMicroseconds(v ? 6 : 60);
  digitalWrite(_pin, HIGH);
  portEXIT_CRITICAL(&muxUno);
  delayMicroseconds(v ? 64 : 10);
}
bool TrincaTermometro::tomarBit() {
  portENTER_CRITICAL(&muxUno);
  digitalWrite(_pin, LOW);
  delayMicroseconds(3);
  digitalWrite(_pin, HIGH);
  delayMicroseconds(8);
  bool v = digitalRead(_pin);
  portEXIT_CRITICAL(&muxUno);
  delayMicroseconds(55);
  return v;
}
void TrincaTermometro::enviar(uint8_t v) {
  for (int i = 0; i < 8; i++) ponerBit((bool)(v >> i & 1));
}
uint8_t TrincaTermometro::recibir() {
  uint8_t v = 0;
  for (int i = 0; i < 8; i++) v |= (uint8_t)tomarBit() << i;
  return v;
}
float TrincaTermometro::temperatura() {
  if (!reiniciar()) return NAN;
  enviar(0xCC);
  enviar(0x44);
  delay(760);
  if (!reiniciar()) return NAN;
  enviar(0xCC);
  enviar(0xBE);
  uint8_t d[9], crc = 0;
  for (auto &x : d) x = recibir();
  for (int i = 0; i < 8; i++) {
    uint8_t x = d[i];
    for (int j = 0; j < 8; j++, x >>= 1) crc = (crc ^ x) & 1 ? (crc >> 1) ^ 0x8C : crc >> 1;
  }
  if (crc != d[8] || (!d[4] && !d[7])) return NAN;
  return (int16_t)(d[1] << 8 | d[0]) / 16.0f;
}

// ------------------------------------------------------------------- servo
static uint8_t canalesServo = 0;
bool TrincaServo::angulo(int g) {
  _ang = constrain(g, 0, 180);
  uint32_t us = _vmin + (long)(_vmax - _vmin) * _ang / 180;
  if (_canal < 0) {
    for (int i = 0; i < trinca::SERVOS && _canal < 0; i++)
      if (!(canalesServo >> i & 1)) _canal = trinca::CANAL_SERVO + i;
    if (_canal < 0) {
      Serial.printf("Trincabot: el maximo es de %d servos a la vez.\n", (int)trinca::SERVOS);
      return false;
    }
    if (!trinca::pwm(_pin, _canal, 50, 14)) {
      _canal = -1;
      return false;
    }
    canalesServo |= 1 << (_canal - trinca::CANAL_SERVO);
  }
  trinca::duty(_pin, _canal, us * 16384UL / 20000);
  return true;
}
void TrincaServo::soltar() {
  if (_canal < 0) return;
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcDetach(_pin);
#else
  ledcDetachPin(_pin);
#endif
  canalesServo &= ~(1 << (_canal - trinca::CANAL_SERVO));
  _canal = -1;
}

// ----------------------------------------------------------------- MPU6050
bool TrincaMPU::iniciar() {
  // despertar, giro a 500 °/s, aceleración a 4 g, filtro de 44 Hz
  _listo = trinca::escribir1(_dir, 0x6B, 0x01) && trinca::escribir1(_dir, 0x1B, 0x08) &&
           trinca::escribir1(_dir, 0x1C, 0x08) && trinca::escribir1(_dir, 0x1A, 0x03);
  if (_listo) delay(50);
  return _listo;
}
bool TrincaMPU::leer() {
  if (!_listo && !iniciar()) return false;
  uint8_t d[14];
  if (!trinca::leer(_dir, 0x3B, d, 14)) return _listo = false;
  auto v = [&](int i) { return (int16_t)(d[i] << 8 | d[i + 1]); };
  ax = v(0) / 8192.0f, ay = v(2) / 8192.0f, az = v(4) / 8192.0f;
  temperatura = v(6) / 340.0f + 36.53f;
  gx = v(8) / 65.5f - _cx, gy = v(10) / 65.5f - _cy, gz = v(12) / 65.5f - _cz;
  return true;
}
void TrincaMPU::calibrarGiro() {
  _cx = _cy = _cz = 0;
  float x = 0, y = 0, z = 0;
  int n = 0;
  for (int i = 0; i < 200; i++) {
    if (leer()) x += gx, y += gy, z += gz, n++;
    delay(3);
  }
  if (n) _cx = x / n, _cy = y / n, _cz = z / n;
}
float TrincaMPU::inclinacionX() { return atan2f(ay, az) * 57.2958f; }
float TrincaMPU::inclinacionY() { return atan2f(-ax, sqrtf(ay * ay + az * az)) * 57.2958f; }

// ---------------------------------------------------------------- TCS34725
bool TrincaColor::iniciar() {
  uint8_t id;
  if (!trinca::leer(0x29, 0x80 | 0x12, &id, 1) || (id != 0x44 && id != 0x4D && id != 0x10)) return false;
  // integración de 50 ms y ganancia x4
  _listo = trinca::escribir1(0x29, 0x81, 0xEB) && trinca::escribir1(0x29, 0x8F, 0x01) &&
           trinca::escribir1(0x29, 0x80, 0x01);
  delay(3);
  _listo = _listo && trinca::escribir1(0x29, 0x80, 0x03);
  delay(55);
  return _listo;
}
bool TrincaColor::leer() {
  if (!_listo && !iniciar()) return false;
  uint8_t d[8];
  if (!trinca::leer(0x29, 0xA0 | 0x14, d, 8)) return _listo = false;
  claro = d[0] | d[1] << 8, rojo = d[2] | d[3] << 8, verde = d[4] | d[5] << 8, azul = d[6] | d[7] << 8;
  return true;
}
const char *TrincaColor::clasificar(uint16_t c, uint16_t r, uint16_t g, uint16_t b) {
  if (c < 150) return "negro";
  float s = r + g + b;
  if (s <= 0) return "negro";
  float R = r / s, G = g / s, B = b / s;
  if (R > 0.40f && G > 0.32f && B < 0.24f) return "amarillo";
  if (R > 0.45f) return "rojo";
  if (G > 0.42f && G > R && G > B) return "verde";
  if (B > 0.40f && B > R) return "azul";
  return "blanco";
}
const char *TrincaColor::nombre() { return leer() ? clasificar(claro, rojo, verde, azul) : "sin sensor"; }
