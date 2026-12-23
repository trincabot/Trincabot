#include "Trincabot.h"
#include "TrincaInterno.h"

namespace trinca {
void i2c() {
  static bool listo = false;
  if (listo) return;
  listo = true;
  if (Trincabot.tarjeta() == TRINCA_OTRA) Wire.begin();  // pines I2C propios de esa tarjeta
  else Wire.begin(SDA_PIN, SCL_PIN);
  Wire.setClock(100000);
}
bool pwm(uint8_t pin, uint8_t canal, uint32_t frecuencia, uint8_t bits) {
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  return ledcAttachChannel(pin, frecuencia, bits, canal);
#else
  if (!ledcSetup(canal, frecuencia, bits)) return false;
  ledcAttachPin(pin, canal);
  return true;
#endif
}
void duty(uint8_t pin, uint8_t canal, uint32_t valor) {
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  (void)canal;
  ledcWrite(pin, valor);
#else
  (void)pin;
  ledcWrite(canal, valor);
#endif
}
bool escribir(uint8_t dir, const uint8_t *datos, size_t n) {
  i2c();
  Wire.beginTransmission(dir);
  Wire.write(datos, n);
  return Wire.endTransmission() == 0;
}
bool leer(uint8_t dir, uint8_t registro, uint8_t *datos, size_t n) {
  i2c();
  Wire.beginTransmission(dir);
  Wire.write(registro);
  if (Wire.endTransmission(false) != 0) return false;
  if (Wire.requestFrom((uint8_t)dir, (uint8_t)n) != (int)n) return false;
  for (size_t i = 0; i < n; i++) datos[i] = Wire.read();
  return true;
}
}  // namespace trinca

// ---------------------------------------------------------------- expansor
bool TrincaExpansorClase::enviar(uint8_t registro, uint16_t valor) {
  uint8_t d[3] = {registro, (uint8_t)valor, (uint8_t)(valor >> 8)};
  return trinca::escribir(_dir, d, 3);
}
bool TrincaExpansorClase::iniciar(uint8_t direccion) {
  _dir = direccion;
  _listo = enviar(0x14, _salida) && enviar(0x0C, _pullup) && enviar(0x00, _iodir);
  return _listo;
}
bool TrincaExpansorClase::conectado() {
  uint8_t x;
  return trinca::leer(_dir, 0x00, &x, 1);
}
bool TrincaExpansorClase::asegurar() {
  if (_listo || iniciar(_dir)) return true;
  if (!_aviso) {
    _aviso = true;
    Serial.println("Trincabot: no encuentro el expansor de los TrincaPin (solo lo trae la V4).");
  }
  return false;
}
void TrincaExpansorClase::modo(uint8_t n, uint8_t m) {
  if (n > 15) return;
  uint16_t b = 1u << n;
  if (m == OUTPUT) _iodir &= ~b;
  else _iodir |= b;
  if (m == INPUT_PULLUP) _pullup |= b;
  else _pullup &= ~b;
  if (!asegurar()) return;
  enviar(0x0C, _pullup);
  enviar(0x00, _iodir);
}
void TrincaExpansorClase::escribir(uint8_t n, bool v) {
  if (n > 15) return;
  uint16_t b = 1u << n;
  if (v) _salida |= b;
  else _salida &= ~b;
  if (!asegurar()) return;
  enviar(0x14, _salida);
  if (_iodir & b) modo(n, OUTPUT);  // encender() sin salida() también funciona
}
bool TrincaExpansorClase::leer(uint8_t n) {
  uint8_t d[2];
  if (n > 15 || !asegurar() || !trinca::leer(_dir, 0x12, d, 2)) return false;
  return (d[n >> 3] >> (n & 7)) & 1;
}
TrincaExpansorClase TrincaExpansor;
#define X(n) TrincaPin &trincaPin##n = TrincaPin##n;
TrincaPin TrincaPin1(1), TrincaPin2(2), TrincaPin3(3), TrincaPin4(4), TrincaPin5(5), TrincaPin6(6), TrincaPin7(7),
    TrincaPin8(8), TrincaPin9(9), TrincaPin10(10), TrincaPin11(11), TrincaPin12(12), TrincaPin13(13), TrincaPin14(14),
    TrincaPin15(15), TrincaPin16(16);
X(1) X(2) X(3) X(4) X(5) X(6) X(7) X(8) X(9) X(10) X(11) X(12) X(13) X(14) X(15) X(16)
#undef X

// ----------------------------------------------------------------- motores
static const uint8_t PIN_MOTOR[2][4][2] = {
    {{25, 16}, {26, 17}, {27, 18}, {14, 19}},  // V3
    {{25, 16}, {26, 17}, {27, 18}, {13, 23}},  // V4
};
static const uint8_t *pinesMotor(uint8_t m) { return PIN_MOTOR[Trincabot.tarjeta() == TRINCA_V4][m]; }

void TrincaMotor::escribir(uint8_t a, uint8_t b) {
  if (_pwm >= 0) {  // puente H de 3 cables
    if (!_listo) {
      pinMode(_in1, OUTPUT);
      pinMode(_in2, OUTPUT);
      _listo = trinca::pwm(_pwm, _m * 2, 20000, 8);
      if (!_listo) return;
    }
    digitalWrite(_in1, a ? HIGH : LOW);
    digitalWrite(_in2, b ? HIGH : LOW);
    trinca::duty(_pwm, _m * 2, a > b ? a : b);
    return;
  }
  uint8_t propios[2] = {(uint8_t)_in1, (uint8_t)_in2};
  if (_in1 < 0 && Trincabot.tarjeta() == TRINCA_OTRA) return;
  const uint8_t *p = _in1 >= 0 ? propios : pinesMotor(_m);
  if (!_listo) {
    _listo = trinca::pwm(p[0], _m * 2, 20000, 8) && trinca::pwm(p[1], _m * 2 + 1, 20000, 8);
    if (!_listo) return;
  }
  trinca::duty(p[0], _m * 2, a);
  trinca::duty(p[1], _m * 2 + 1, b);
}
void TrincaMotor::pines(int a, int b, int pwm) {
  _in1 = a, _in2 = b, _pwm = pwm;
  _listo = false;
}
void TrincaMotor::mover(int v) {
  _vel = constrain(v, -100, 100);
  int s = (_inv ? -_vel : _vel) * 255 / 100;
  escribir(s > 0 ? s : 0, s < 0 ? -s : 0);
}
void TrincaMotor::frenar() {
  _vel = 0;
  escribir(255, 255);
}
TrincaMotor TrincaMotor1(1), TrincaMotor2(2), TrincaMotor3(3), TrincaMotor4(4);
static TrincaMotor *const MOTOR[4] = {&TrincaMotor1, &TrincaMotor2, &TrincaMotor3, &TrincaMotor4};
static TrincaNeo *const NEO[4] = {&TrincaNeo1, &TrincaNeo2, &TrincaNeo3, &TrincaNeo4};

// ------------------------------------------------------------------- robot
void TrincabotClase::iniciar(TrincaTarjeta t) {
  _tarjeta = t;
  if (!Serial) Serial.begin(115200);
  trinca::i2c();
  parar();
  if (t == TRINCA_V4) {
    apagarLuces();
    TrincaExpansor.iniciar();
  }
}
void TrincabotClase::mover(int izq, int der) {
  for (int i = 0; i < 4; i++)
    if (_lado[i]) MOTOR[_lado[i] - 1]->mover(i < 2 ? izq : der);
}
void TrincabotClase::frenar() {
  for (int i = 0; i < 4; i++)
    if (_lado[i]) MOTOR[_lado[i] - 1]->frenar();
}
void TrincabotClase::lados(uint8_t a, uint8_t b, uint8_t c, uint8_t d) {
  uint8_t n[4] = {a, b, c, d};
  parar();
  for (int i = 0; i < 4; i++) _lado[i] = n[i] <= 4 ? n[i] : 0;
}
void TrincabotClase::puenteH(int a, int b, int c, int d) {
  TrincaMotor1.pines(a, b);
  TrincaMotor2.pines(c, d);
  lados(1, 0, 2, 0);
}
void TrincabotClase::puenteH(int pa, int a, int b, int pc, int c, int d) {
  TrincaMotor1.pines(a, b, pa);
  TrincaMotor2.pines(c, d, pc);
  lados(1, 0, 2, 0);
}
void TrincabotClase::colores(const char *nombre) {
  if (_tarjeta != TRINCA_V4) return;  // en la V3 esos pines son de motores y buzzer
  for (auto n : NEO) n->color(nombre);
}
void TrincabotClase::apagarLuces() { colores("negro"); }
void TrincabotClase::pito(unsigned int f, unsigned long ms) {
  if (_tarjeta != TRINCA_V3) return;
  static TrincaBuzzer b(32);
  b.tono(f, ms);
}
void TrincabotClase::ayuda(Print &s) {
  s.println("Trincabot " TRINCABOT_VERSION);
  s.println("Luces:    TrincaNeo1 a TrincaNeo4   ->  TrincaNeo1.verde(HIGH);");
  verColores(s);
  s.println("Pines:    TrincaPin1 a TrincaPin16  ->  digitalWrite(TrincaPin1, HIGH);");
  s.println("Motores:  TrincaMotor1 a 4, Trincabot.adelante(70), atras, izquierda, derecha, parar");
  s.println("Distancia: TrincaUltrasonico, TrincaLaser");
  s.println("Clima:    TrincaDHT, TrincaPresion, TrincaTermometro");
  s.println("Luz:      TrincaLDR, TrincaLux, TrincaColor, TrincaLlama");
  s.println("Robot:    TrincaLinea, TrincaInfrarrojo, TrincaMPU, TrincaBrujula, TrincaEncoder");
  s.println("Entorno:  TrincaGas, TrincaSuelo, TrincaLluvia, TrincaSonido, TrincaPIR, TrincaVibracion, TrincaIman");
  s.println("Entradas: TrincaBoton, TrincaPotenciometro, TrincaJoystick, TrincaRemoto, TrincaFuerza, TrincaFlexion");
  s.println("Medida:   TrincaBalanza, TrincaCorriente");
  s.println("Salidas:  TrincaServo, TrincaServos16, TrincaLed, TrincaRele, TrincaBuzzer");
  s.println("Pantallas: TrincaPantalla (OLED), TrincaLCD, TrincaNumeros");
  s.println("Controles: TrincaHomeX, TrincaXbox, TrincaPS3, TrincaPS4, TrincaBluetooth, TrincaWifi");
  s.println("Ejemplos: Archivo > Ejemplos > Trincabot");
}
int TrincabotClase::buscarI2C(Print &s) {
  trinca::i2c();
  int n = 0;
  for (uint8_t d = 8; d < 120; d++) {
    Wire.beginTransmission(d);
    if (Wire.endTransmission() != 0) continue;
    n++;
    const char *q = d >= 0x20 && d <= 0x27 ? (d == 0x20 ? "expansor TrincaPin" : "pantalla LCD")
                    : d == 0x29           ? "sensor de color o laser"
                    : d == 0x23 || d == 0x5C ? "sensor de luz BH1750"
                    : d == 0x76 || d == 0x77 ? "presion BMP280 o BME280"
                    : d == 0x0D || d == 0x1E ? "brujula"
                    : d == 0x40              ? "corriente INA219 o servos PCA9685"
                    : d == 0x3C || d == 0x3D ? "pantalla OLED"
                    : d == 0x3F           ? "pantalla LCD"
                    : d == 0x68 || d == 0x69 ? "MPU6050"
                                          : "otro modulo";
    s.printf("I2C 0x%02X: %s\n", d, q);
  }
  if (!n) s.println("No hay nada conectado en los puertos I2C.");
  return n;
}
TrincabotClase Trincabot;
