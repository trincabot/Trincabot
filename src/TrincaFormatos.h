// Cómo envía sus datos cada control
#pragma once
#include "TrincaControl.h"
namespace trinca {
// Home X: palancas LX LY RX RY (0 a 255), flechas, botones, gatillos
inline bool leerHomeX(const uint8_t *d, size_t n, TrincaEstado &e) {
  if (n < 4) return false;
  auto eje = [](int v) { return TrincaControl::zonaMuerta((v * 200 - 25500) / 255); };
  e = TrincaEstado();
  e.lx = eje(d[0]), e.ly = eje(255 - d[1]), e.rx = eje(d[2]), e.ry = eje(255 - d[3]);
  if (n >= 6) {
    uint8_t f = d[4], q = d[5];  // flechas de 0 a 7 en el sentido del reloj, otro valor = sueltas
    e.arriba = f == 0 || f == 1 || f == 7, e.derecha = f >= 1 && f <= 3;
    e.abajo = f >= 3 && f <= 5, e.izquierda = f >= 5 && f <= 7;
    e.a = q & 1, e.b = q >> 1 & 1, e.x = q >> 3 & 1, e.y = q >> 4 & 1, e.lb = q >> 6 & 1, e.rb = q >> 7 & 1;
  }
  if (n >= 7) e.lt = d[6] & 1 ? 100 : 0, e.rt = d[6] & 2 ? 100 : 0;
  return true;
}
// Xbox Series y One con Bluetooth: 16 bytes
inline bool leerXbox(const uint8_t *d, size_t n, TrincaEstado &e) {
  if (n < 15) return false;
  auto w = [&](int i) { return (int32_t)(d[i] | d[i + 1] << 8); };
  auto eje = [&](int i) { return TrincaControl::zonaMuerta((w(i) - 32768) * 100 / 32767); };
  e = TrincaEstado();
  e.lx = eje(0), e.ly = -eje(2), e.rx = eje(4), e.ry = -eje(6);
  e.lt = min(w(8), (int32_t)1023) * 100 / 1023, e.rt = min(w(10), (int32_t)1023) * 100 / 1023;
  uint8_t f = d[12], q = d[13], s = d[14];  // flechas de 1 a 8, 0 = sueltas
  e.arriba = f == 1 || f == 2 || f == 8, e.derecha = f >= 2 && f <= 4;
  e.abajo = f >= 4 && f <= 6, e.izquierda = f >= 6 && f <= 8;
  e.a = q & 1, e.b = q >> 1 & 1, e.x = q >> 3 & 1, e.y = q >> 4 & 1, e.lb = q >> 6 & 1, e.rb = q >> 7 & 1;
  e.select = s >> 2 & 1, e.start = s >> 3 & 1, e.casa = s >> 4 & 1, e.ls = s >> 5 & 1, e.rs = s >> 6 & 1;
  return true;
}
}  // namespace trinca
