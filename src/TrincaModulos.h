// Más módulos y sensores de Trincabot
#pragma once
#include <Arduino.h>
#include "TrincaVL53L0X.h"

// ---------------------------------------------------------------- salidas
class TrincaLed {
 public:
  explicit TrincaLed(uint8_t pin, bool activoEnBajo = false) : _pin(pin), _bajo(activoEnBajo) {}
  void encender() { escribir(true); }
  void apagar() { escribir(false); }
  void cambiar() { escribir(!_v); }
  void escribir(bool v);
  bool encendido() const { return _v; }

 private:
  uint8_t _pin;
  bool _bajo, _v = false, _listo = false;
};
class TrincaRele : public TrincaLed {  // casi todos los relés se activan con LOW
 public:
  explicit TrincaRele(uint8_t pin, bool activoEnBajo = true) : TrincaLed(pin, activoEnBajo) {}
};

class TrincaBuzzer {
 public:
  explicit TrincaBuzzer(uint8_t pin = 32) : _pin(pin) {}  // 32 = buzzer de la V3
  void tono(unsigned int frecuencia, unsigned long ms);
  void nota(const char *nombre, unsigned long ms = 300, int octava = 5);  // "do", "re", "fa#"...
  void silencio();
  void inicio();
  void bien();
  void error();
  void alegria();  // Himno a la alegría
  static unsigned int frecuencia(const char *nombre, int octava);

 private:
  uint8_t _pin;
  bool _listo = false;
};

// 16 servos con el módulo PCA9685 (I2C). Alimenta los servos aparte
class TrincaServos16 {
 public:
  explicit TrincaServos16(uint8_t direccion = 0x40) : _dir(direccion) {}
  bool iniciar();
  bool angulo(uint8_t servo, int grados);  // servo: 1 a 16
  void soltar(uint8_t servo);

 private:
  bool escribir(uint8_t n, uint16_t v);
  uint8_t _dir;
  bool _listo = false;
};

// Pantalla de 4 números TM1637
class TrincaNumeros {
 public:
  TrincaNumeros(uint8_t clk, uint8_t dio) : _clk(clk), _dio(dio) {}
  void mostrar(int numero);        // -999 a 9999
  void hora(int horas, int minutos);
  void borrar();
  void brillo(uint8_t nivel) { _brillo = nivel > 7 ? 7 : nivel; }
  static void digitos(int numero, uint8_t s[4]);

 private:
  void enviar(const uint8_t s[4]);
  void inicio();
  void fin();
  void byteDe(uint8_t v);
  uint8_t _clk, _dio, _brillo = 4;
};

// --------------------------------------------------------------- entradas
class TrincaJoystick {
 public:
  TrincaJoystick(uint8_t pinX, uint8_t pinY, int pinBoton = -1) : _x(pinX), _y(pinY), _b(pinBoton) {}
  void calibrar();  // con la palanca quieta
  int x();          // -100 a 100
  int y();
  bool presionado();

 private:
  int leer(uint8_t pin, int centro);
  uint8_t _x, _y;
  int _b, _cx = 1900, _cy = 1900;
};

class TrincaEncoder {
 public:
  explicit TrincaEncoder(uint8_t pinA, int pinB = -1) : _a(pinA), _b(pinB) {}
  void iniciar();
  long pulsos();
  void reiniciar();
  float vueltas(int pulsosPorVuelta) { return (float)pulsos() / pulsosPorVuelta; }

 private:
  static void contar(void *yo);
  uint8_t _a;
  int _b;
  volatile long _n = 0;
  bool _listo = false;
};

// Control remoto infrarrojo tipo NEC (los de los kits de Arduino)
class TrincaRemoto {
 public:
  explicit TrincaRemoto(uint8_t pin) : _pin(pin) {}
  void iniciar();
  bool hayTecla();
  uint8_t tecla() const { return _tecla; }  // código de la última tecla
  void pulso(uint32_t us);                  // uso interno

 private:
  static void cambio(void *yo);
  uint8_t _pin, _tecla = 0;
  volatile uint32_t _datos = 0, _antes = 0;
  volatile int8_t _n = -1;
  volatile bool _nueva = false;
  volatile uint8_t _codigo = 0;
  bool _listo = false;
};

// ------------------------------------------------------------ medidas I2C
// Láser VL53L0X
class TrincaLaser {
 public:
  bool iniciar();
  float cm();  // -1 si no ve nada

 private:
  TrincaVL53L0X _s;
  bool _listo = false;
};

class TrincaLux {  // luz BH1750
 public:
  explicit TrincaLux(uint8_t direccion = 0x23) : _dir(direccion) {}
  float lux();     // -1 si no responde

 private:
  uint8_t _dir;
  bool _listo = false;
};

class TrincaPresion {  // BMP280 y BME280
 public:
  explicit TrincaPresion(uint8_t direccion = 0x76) : _dir(direccion) {}
  bool iniciar();
  float temperatura();  // °C
  float presion();      // hPa
  float humedad();      // % (solo BME280)
  float altura(float nivelDelMar = 1013.25f);  // metros

 private:
  bool leer();
  friend struct TrincaPrueba;
  void calcular(int32_t t, int32_t p, int32_t h);
  uint8_t _dir;
  bool _listo = false, _bme = false;
  uint16_t calT1 = 0, calP1 = 0;
  int16_t calT[2] = {0}, calP[8] = {0}, calH2 = 0, calH4 = 0, calH5 = 0;
  uint8_t calH1 = 0, calH3 = 0;
  int8_t calH6 = 0;
  float _t = NAN, _p = NAN, _h = NAN;
};

class TrincaBrujula {  // QMC5883L y HMC5883L
 public:
  bool iniciar();
  bool leer();
  int x = 0, y = 0, z = 0;
  float grados();                 // 0 = norte. Calíbrala lejos de los motores
  void calibrar(unsigned long ms = 10000);  // gira el robot en círculos

 private:
  uint8_t _dir = 0;
  float _ox = 0, _oy = 0;
};

class TrincaCorriente {  // INA219, módulo con resistencia de 0,1 ohmios
 public:
  explicit TrincaCorriente(uint8_t direccion = 0x40) : _dir(direccion) {}
  float voltios();
  float miliamperios();

 private:
  bool leer(uint8_t registro, int16_t &v);
  uint8_t _dir;
};

// Balanza con HX711
class TrincaBalanza {
 public:
  TrincaBalanza(uint8_t dt, uint8_t sck) : _dt(dt), _sck(sck) {}
  bool ponerCero();                      // sin peso
  bool calibrar(float gramosConocidos);  // con un peso conocido encima
  void factor(float f) { _f = f; }       // el que imprimió calibrar()
  float factor() const { return _f; }
  float gramos();

 private:
  bool leer(long &v, int veces = 5);
  uint8_t _dt, _sck;
  long _cero = 0;
  float _f = 1;
};
