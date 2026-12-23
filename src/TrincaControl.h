// Lo que comparten todos los controles: Home X, Xbox, PS3 y PS4
#pragma once
#include "Trincabot.h"

struct TrincaEstado {
  int8_t lx = 0, ly = 0, rx = 0, ry = 0;  // -100 a 100, arriba y derecha positivos
  uint8_t lt = 0, rt = 0;                 // 0 a 100
  bool a = 0, b = 0, x = 0, y = 0, lb = 0, rb = 0, ls = 0, rs = 0, select = 0, start = 0, casa = 0;
  bool arriba = 0, abajo = 0, izquierda = 0, derecha = 0;
};

class TrincaControl {
 public:
  virtual ~TrincaControl() {}
  virtual bool conectado() = 0;
  virtual void atender() {}  // dentro de loop()

  // Palancas: -100 a 100
  int izquierdaX() { return leer().lx; }
  int izquierdaY() { return leer().ly; }
  int derechaX() { return leer().rx; }
  int derechaY() { return leer().ry; }
  // Botones. En Play: a = equis, b = círculo, x = cuadrado, y = triángulo
  bool a() { return leer().a; }
  bool b() { return leer().b; }
  bool x() { return leer().x; }
  bool y() { return leer().y; }
  bool equis() { return a(); }
  bool circulo() { return b(); }
  bool cuadrado() { return x(); }
  bool triangulo() { return y(); }
  bool lb() { return leer().lb; }  // L1
  bool rb() { return leer().rb; }  // R1
  int lt() { return leer().lt; }   // L2: 0 a 100
  int rt() { return leer().rt; }   // R2: 0 a 100
  bool select() { return leer().select; }
  bool start() { return leer().start; }
  bool palancaIzquierda() { return leer().ls; }
  bool palancaDerecha() { return leer().rs; }
  bool arriba() { return leer().arriba; }
  bool abajo() { return leer().abajo; }
  bool izquierda() { return leer().izquierda; }
  bool derecha() { return leer().derecha; }

  // Avanza con la palanca izquierda y gira con la derecha
  void manejar() {
    if (!conectado()) {
      Trincabot.parar();
      _vi = _vd = 0;
      return;
    }
    TrincaEstado e = leer();
    int f = e.ly * _avance / 100, g = e.rx * _giro / 100;
    mover(constrain(f + g, -100, 100), constrain(f - g, -100, 100));
  }
  // Como Trincabot.mover pero acelerando suave
  void mover(int izq, int der) {
    unsigned long t = millis();
    if (_suave && t - _antes < 20) return;
    _antes = t;
    _vi = paso(_vi, izq), _vd = paso(_vd, der);
    Trincabot.mover(_vi, _vd);
  }
  void velocidad(int p) { _avance = constrain(p, 0, 100); }       // avance, 0 a 100
  void velocidadGiro(int p) { _giro = constrain(p, 0, 100); }
  int velocidad() const { return _avance; }
  int velocidadGiro() const { return _giro; }
  void suavidad(int paso) { _suave = constrain(paso, 0, 100); }   // 0 = sin suavizar

  static int zonaMuerta(int v, int m = 14) { return v > -m && v < m ? 0 : constrain(v, -100, 100); }

 protected:
  virtual TrincaEstado leer() = 0;

 private:
  int paso(int v, int meta) {
    if (!_suave) return meta;
    return v < meta ? min(v + _suave, meta) : max(v - _suave, meta);
  }
  int _avance = 100, _giro = 100, _vi = 0, _vd = 0, _suave = 8;
  unsigned long _antes = 0;
};
