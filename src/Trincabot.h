// Trincabot - librería oficial para las tarjetas Trincabot V4 y V3 (ESP32)
// https://trincabot.com
#pragma once
#include <Arduino.h>

#if !defined(ARDUINO_ARCH_ESP32)
#error "La libreria Trincabot es para tarjetas ESP32. En Herramientas > Placa elige: ESP32 Dev Module"
#endif

#include <Wire.h>

#define TRINCABOT_VERSION "1.1.0"

// TRINCA_OTRA: ESP32 o ESP32-S3 con un puente H externo (ver Trincabot.puenteH)
enum TrincaTarjeta : uint8_t { TRINCA_OTRA = 0, TRINCA_V3 = 3, TRINCA_V4 = 4 };

// ---------------------------------------------------------------- luces RGB
// TrincaNeo1 a TrincaNeo4: luces de la V4. En el mismo conector se puede
// colocar una tira o un anillo: TrincaNeo1.cantidad(12);
class TrincaNeo {
 public:
  explicit TrincaNeo(uint8_t pin) : _pin(pin) {}
  void color(uint8_t rojo, uint8_t verde, uint8_t azul);  // pinta todas
  void color(const char *nombre);                         // "rojo", "verde", "azul"...
  // Escribe TrincaNeo1. y el editor te muestra los colores: TrincaNeo1.verde(HIGH);
  void rojo(bool e = HIGH) { ponerColor("rojo", e); }
  void verde(bool e = HIGH) { ponerColor("verde", e); }
  void azul(bool e = HIGH) { ponerColor("azul", e); }
  void amarillo(bool e = HIGH) { ponerColor("amarillo", e); }
  void naranja(bool e = HIGH) { ponerColor("naranja", e); }
  void morado(bool e = HIGH) { ponerColor("morado", e); }
  void rosado(bool e = HIGH) { ponerColor("rosado", e); }
  void celeste(bool e = HIGH) { ponerColor("celeste", e); }
  void blanco(bool e = HIGH) { ponerColor("blanco", e); }
  void ponerColor(const char *nombre, bool encendido) { encendido ? color(nombre) : apagar(); }
  void apagar() { color((uint8_t)0, (uint8_t)0, (uint8_t)0); }
  void brillo(uint8_t porcentaje);                        // 0 a 100
  bool cantidad(uint16_t luces);                          // tira o anillo conectado
  void pixel(uint16_t numero, uint8_t rojo, uint8_t verde, uint8_t azul);  // 1, 2, 3...
  void pixel(uint16_t numero, const char *nombre);
  void mostrar();                                         // envía los pixeles
  uint8_t pin() const { return _pin; }
  static bool buscarColor(const char *nombre, uint8_t &r, uint8_t &g, uint8_t &b);

 private:
  bool preparar();
  uint8_t _pin;
  uint8_t _brillo = 40;
  uint16_t _n = 1;
  uint8_t *_datos = nullptr;
  void *_rmt = nullptr;
  bool _listo = false;
};
extern TrincaNeo TrincaNeo1, TrincaNeo2, TrincaNeo3, TrincaNeo4;
extern TrincaNeo &trincaNeo1, &trincaNeo2, &trincaNeo3, &trincaNeo4;  // también en minúscula

// ------------------------------------------------- expansor I2C (MCP23017)
class TrincaExpansorClase {
 public:
  bool iniciar(uint8_t direccion = 0x20);
  bool conectado();
  void modo(uint8_t n, uint8_t modo);  // n: 0 a 15
  void escribir(uint8_t n, bool valor);
  bool leer(uint8_t n);
  bool ultimo(uint8_t n) const { return _salida >> n & 1; }

 private:
  bool asegurar();
  bool enviar(uint8_t registro, uint16_t valor);
  uint8_t _dir = 0x20;
  bool _listo = false, _aviso = false;
  uint16_t _iodir = 0xFFFF, _pullup = 0, _salida = 0;
};
extern TrincaExpansorClase TrincaExpansor;

// TrincaPin1 a TrincaPin8 = A0 a A7, TrincaPin9 a TrincaPin16 = B0 a B7
class TrincaPin {
 public:
  explicit TrincaPin(uint8_t numero) : _n(numero - 1) {}
  void salida() { TrincaExpansor.modo(_n, OUTPUT); }
  void entrada() { TrincaExpansor.modo(_n, INPUT); }
  void boton() { TrincaExpansor.modo(_n, INPUT_PULLUP); }  // botón entre el pin y GND
  void encender() { escribir(true); }
  void apagar() { escribir(false); }
  void cambiar() { escribir(!TrincaExpansor.ultimo(_n)); }
  void escribir(bool valor) { TrincaExpansor.escribir(_n, valor); }
  bool leer() { return TrincaExpansor.leer(_n); }
  bool presionado() { return !leer(); }                     // para usar con boton()
  void modo(uint8_t m) { TrincaExpansor.modo(_n, m); }

 private:
  uint8_t _n;
};
extern TrincaPin TrincaPin1, TrincaPin2, TrincaPin3, TrincaPin4, TrincaPin5, TrincaPin6, TrincaPin7, TrincaPin8,
    TrincaPin9, TrincaPin10, TrincaPin11, TrincaPin12, TrincaPin13, TrincaPin14, TrincaPin15, TrincaPin16;

extern TrincaPin &trincaPin1, &trincaPin2, &trincaPin3, &trincaPin4, &trincaPin5, &trincaPin6, &trincaPin7, &trincaPin8,
    &trincaPin9, &trincaPin10, &trincaPin11, &trincaPin12, &trincaPin13, &trincaPin14, &trincaPin15, &trincaPin16;

// También funcionan con las órdenes de siempre: digitalWrite(TrincaPin1, HIGH);
#ifndef pinMode
inline void pinMode(TrincaPin &p, uint8_t m) { p.modo(m); }
#endif
#ifndef digitalWrite
inline void digitalWrite(TrincaPin &p, uint8_t v) { p.escribir(v); }
#endif
// Luz, color y encendido o apagado: digitalWrite(TrincaNeo1, "verde", HIGH);
inline void digitalWrite(TrincaNeo &luz, const char *color, uint8_t v) { luz.ponerColor(color, v); }
#ifndef digitalRead
inline int digitalRead(TrincaPin &p) { return p.leer(); }
#endif

// ------------------------------------------------------------------ motores
class TrincaMotor {
 public:
  explicit TrincaMotor(uint8_t numero) : _m(numero - 1) {}
  void mover(int velocidad);  // -100 (atrás) a 100 (adelante)
  void parar() { mover(0); }  // queda libre
  void frenar();              // se detiene en seco
  void invertir(bool si = true) { _inv = si; }
  void pines(int in1, int in2, int pwm = -1);  // para un puente H externo
  int velocidad() const { return _vel; }

 private:
  void escribir(uint8_t a, uint8_t b);
  uint8_t _m;
  bool _inv = false, _listo = false;
  int _vel = 0;
  int8_t _in1 = -1, _in2 = -1, _pwm = -1;
};
extern TrincaMotor TrincaMotor1, TrincaMotor2, TrincaMotor3, TrincaMotor4;

// ------------------------------------------------------ el robot completo
class TrincabotClase {
 public:
  void iniciar(TrincaTarjeta tarjeta = TRINCA_V4);
  TrincaTarjeta tarjeta() const { return _tarjeta; }
  void adelante(int velocidad = 70) { mover(velocidad, velocidad); }
  void atras(int velocidad = 70) { mover(-velocidad, -velocidad); }
  void izquierda(int velocidad = 60) { mover(-velocidad, velocidad); }
  void derecha(int velocidad = 60) { mover(velocidad, -velocidad); }
  void mover(int izquierda, int derecha);
  void parar() { mover(0, 0); }
  void frenar();
  // Qué motores van a cada lado (0 = ninguno). De fábrica: 3 y 4 izquierda, 1 y 2 derecha
  void lados(uint8_t izq1, uint8_t izq2, uint8_t der1, uint8_t der2);
  // Dos motores con puente H externo de 2 cables por motor (DRV8833, L9110...)
  void puenteH(int izq1, int izq2, int der1, int der2);
  // Puente H de 3 cables por motor (TB6612, L298N...): PWM, IN1 e IN2
  void puenteH(int pwmIzq, int izq1, int izq2, int pwmDer, int der1, int der2);
  void colores(const char *nombre);  // las 4 luces a la vez
  void apagarLuces();
  void pito(unsigned int frecuencia, unsigned long ms);  // V3: buzzer de la tarjeta
  void verColores(Print &salida = Serial);               // lista los colores que hay
  void ayuda(Print &salida = Serial);                    // lista todo lo que trae la librería
  int buscarI2C(Print &salida = Serial);                 // lista lo conectado

 private:
  TrincaTarjeta _tarjeta = TRINCA_V4;
  uint8_t _lado[4] = {3, 4, 1, 2};
};
extern TrincabotClase Trincabot;

#include "TrincaSensores.h"
#include "TrincaModulos.h"
#include "TrincaPantallas.h"
