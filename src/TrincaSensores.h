// Sensores y servos de Trincabot
#pragma once
#include <Arduino.h>

// Cualquier sensor analógico: luz, gas, humedad de suelo, potenciómetro...
class TrincaAnalogico {
 public:
  explicit TrincaAnalogico(uint8_t pin) : _pin(pin) {}
  int leer() { return analogRead(_pin); }  // 0 a 4095
  int porcentaje();                        // 0 a 100

 private:
  uint8_t _pin;
};

// Botón o sensor de sí/no (infrarrojo, movimiento, final de carrera)
class TrincaDigital {
 public:
  // activoEnBajo = true: el sensor entrega 0 cuando detecta (casi todos los infrarrojos)
  explicit TrincaDigital(uint8_t pin, bool activoEnBajo = true) : _pin(pin), _bajo(activoEnBajo) {}
  bool detecta();
  bool presionado() { return detecta(); }

 private:
  uint8_t _pin;
  bool _bajo, _listo = false;
};

// Los mismos sensores con su nombre, para que el programa se entienda mejor
using TrincaPotenciometro = TrincaAnalogico;
using TrincaLDR = TrincaAnalogico;      // fotorresistencia
using TrincaGas = TrincaAnalogico;      // MQ-2, MQ-135... (su salida da hasta 5 V: usa divisor)
using TrincaSuelo = TrincaAnalogico;    // humedad de suelo
using TrincaLluvia = TrincaAnalogico;
using TrincaSonido = TrincaAnalogico;
using TrincaFuerza = TrincaAnalogico;
using TrincaFlexion = TrincaAnalogico;
using TrincaBoton = TrincaDigital;      // botón entre el pin y GND
using TrincaInfrarrojo = TrincaDigital;
using TrincaLlama = TrincaDigital;
using TrincaVibracion = TrincaDigital;
using TrincaIman = TrincaDigital;       // efecto Hall o reed switch
class TrincaPIR : public TrincaDigital {  // movimiento: entrega 1 al detectar
 public:
  explicit TrincaPIR(uint8_t pin) : TrincaDigital(pin, false) {}
};

// Ultrasonido HC-SR04
class TrincaUltrasonico {
 public:
  TrincaUltrasonico(uint8_t trig, uint8_t echo) : _t(trig), _e(echo) {}
  float cm();  // -1 si no ve nada
  bool hayObstaculo(float menosDeCm) {
    float d = cm();
    return d > 0 && d < menosDeCm;
  }

 private:
  uint8_t _t, _e;
  bool _listo = false;
};

// De 2 a 8 sensores de línea, de izquierda a derecha
class TrincaLinea {
 public:
  template <typename... P>
  explicit TrincaLinea(P... pines) : _pin{(uint8_t)pines...}, _n(sizeof...(pines)) {
    static_assert(sizeof...(pines) >= 1 && sizeof...(pines) <= 8, "Usa de 1 a 8 sensores de linea");
    reiniciar();
  }
  void reiniciar();
  void calibrar(unsigned long ms = 3000);      // mueve el robot sobre la línea mientras calibra
  void lineaBlanca(bool si = true) { _blanca = si; }
  void lecturaInvertida(bool si = true) { _inv = si; }  // si tu sensor da MENOS sobre negro
  int leer(uint8_t numero);                    // 1, 2, 3... devuelve 0 (fondo) a 100 (línea)
  bool enLinea(uint8_t numero) { return leer(numero) > 50; }
  int posicion();                              // -100 (izquierda) a 100 (derecha)
  bool perdida() const { return _perdida; }

 private:
  uint8_t _pin[8];
  uint8_t _n;
  uint16_t _vmin[8], _vmax[8];
  bool _blanca = false, _inv = false, _perdida = false;
  int _pos = 0;
};

// Temperatura y humedad DHT11 y DHT22
class TrincaDHT {
 public:
  explicit TrincaDHT(uint8_t pin, uint8_t tipo = 11) : _pin(pin), _tipo(tipo) {}
  float temperatura() { return leer() ? _temp : NAN; }  // °C
  float humedad() { return leer() ? _hum : NAN; }       // %
  static bool decodificar(const uint8_t d[5], uint8_t tipo, float &t, float &h);

 private:
  bool leer();
  uint8_t _pin, _tipo;
  float _temp = NAN, _hum = NAN;
  unsigned long _cuando = 0;
  bool _ok = false, _leido = false;
};

// Termómetro sumergible DS18B20 (uno por pin)
class TrincaTermometro {
 public:
  explicit TrincaTermometro(uint8_t pin) : _pin(pin) {}
  float temperatura();  // °C, NAN si no responde. Tarda 0,75 s

 private:
  bool reiniciar();
  void ponerBit(bool v);
  bool tomarBit();
  void enviar(uint8_t v);
  uint8_t recibir();
  uint8_t _pin;
};

// Servo de 180 grados. Hasta 4 a la vez
class TrincaServo {
 public:
  explicit TrincaServo(uint8_t pin, int minUs = 500, int maxUs = 2500) : _pin(pin), _vmin(minUs), _vmax(maxUs) {}
  bool angulo(int grados);  // 0 a 180
  int angulo() const { return _ang; }
  void soltar();

 private:
  uint8_t _pin;
  int _vmin, _vmax, _ang = 90;
  int8_t _canal = -1;
};

// Acelerómetro y giroscopio MPU6050 (puerto I2C)
class TrincaMPU {
 public:
  explicit TrincaMPU(uint8_t direccion = 0x68) : _dir(direccion) {}
  bool iniciar();
  bool leer();              // actualiza todos los valores
  void calibrarGiro();      // con el robot quieto
  float ax = 0, ay = 0, az = 0;  // aceleración en g
  float gx = 0, gy = 0, gz = 0;  // giro en grados por segundo
  float temperatura = 0;
  float inclinacionX();     // grados
  float inclinacionY();

 private:
  uint8_t _dir;
  bool _listo = false;
  float _cx = 0, _cy = 0, _cz = 0;
};

// Sensor de color TCS34725 (puerto I2C)
class TrincaColor {
 public:
  bool iniciar();
  bool leer();
  uint16_t claro = 0, rojo = 0, verde = 0, azul = 0;
  const char *nombre();  // "rojo", "verde", "azul", "amarillo", "blanco" o "negro"
  static const char *clasificar(uint16_t c, uint16_t r, uint16_t g, uint16_t b);

 private:
  bool _listo = false;
};
