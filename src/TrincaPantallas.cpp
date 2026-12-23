#include "Trincabot.h"
#include "TrincaInterno.h"
#include "TrincaLetra.h"

// Lee una letra UTF-8 y la entrega en Latin-1
static uint8_t siguiente(const char *&p) {
  uint8_t c = *p++;
  if (c < 0x80) return c;
  if ((c & 0xE0) == 0xC0 && *p) {
    uint16_t v = (c & 0x1F) << 6 | (*p++ & 0x3F);
    return v < 256 ? v : '?';
  }
  while ((*p & 0xC0) == 0x80) p++;
  return '?';
}

// -------------------------------------------------------------------- OLED
bool TrincaPantalla::orden(const uint8_t *c, size_t n) {
  uint8_t d[28] = {0x00};
  if (n > 27) return false;
  memcpy(d + 1, c, n);
  return trinca::escribir(_dir, d, n + 1);
}
bool TrincaPantalla::iniciar() {
  static const uint8_t C[] = {0xAE, 0xD5, 0x80, 0xA8, 0x3F, 0xD3, 0x00, 0x40, 0x8D, 0x14, 0x20, 0x00, 0xA1,
                              0xC8, 0xDA, 0x12, 0x81, 0xCF, 0xD9, 0xF1, 0xDB, 0x40, 0xA4, 0xA6, 0x2E, 0xAF};
  _listo = orden(C, sizeof(C));
  if (_listo) mostrar();
  else Serial.println("Trincabot: no encuentro la pantalla OLED en el puerto I2C.");
  return _listo;
}
void TrincaPantalla::mostrar() {
  if (!_listo) return;
  static const uint8_t V[] = {0x21, 0, 127, 0x22, 0, 7};
  if (!orden(V, 6)) {
    _listo = false;
    return;
  }
  uint8_t d[33] = {0x40};
  for (int i = 0; i < 1024; i += 32) {
    memcpy(d + 1, _b + i, 32);
    trinca::escribir(_dir, d, 33);
  }
}
void TrincaPantalla::borrar() {
  memset(_b, 0, sizeof(_b));
  mostrar();
}
void TrincaPantalla::punto(int x, int y, bool si) {
  if (x < 0 || y < 0 || x > 127 || y > 63) return;
  uint8_t &q = _b[x + (y >> 3) * 128], b = 1 << (y & 7);
  if (si) q |= b;
  else q &= ~b;
}
void TrincaPantalla::escribir(uint8_t ren, const String &txt, uint8_t columna, uint8_t t) {
  if (!_listo && !iniciar()) return;
  if (ren < 1 || columna < 1) return;
  t = constrain(t, 1, 4);
  int x = (columna - 1) * 8, y = (ren - 1) * 8;
  if (columna == 1 && t == 1)
    for (int i = 0; i < 128; i++)
      if (ren <= 8) _b[(ren - 1) * 128 + i] = 0;  // limpia el renglón antes de escribir
  const char *p = txt.c_str();
  while (*p && x < 128) {
    uint8_t c = siguiente(p), g[8];
    memcpy_P(g, TRINCA_LETRA['?' - 32], 8);
    if (c >= 32 && c < 127) memcpy_P(g, TRINCA_LETRA[c - 32], 8);
    else
      for (auto &e : TRINCA_EXTRA)
        if (pgm_read_byte(&e.codigo) == c) memcpy_P(g, e.c, 8);
    for (int i = 0; i < 8 * t; i++)
      for (int j = 0; j < 8 * t; j++) punto(x + i, y + j, g[i / t] >> (j / t) & 1);
    x += 8 * t;
  }
  mostrar();
}
void TrincaPantalla::linea(int x0, int y0, int x1, int y1) {
  int dx = abs(x1 - x0), dy = -abs(y1 - y0), sx = x0 < x1 ? 1 : -1, sy = y0 < y1 ? 1 : -1, e = dx + dy;
  for (;;) {
    punto(x0, y0);
    if (x0 == x1 && y0 == y1) break;
    int e2 = 2 * e;
    if (e2 >= dy) e += dy, x0 += sx;
    if (e2 <= dx) e += dx, y0 += sy;
  }
}
void TrincaPantalla::rectangulo(int x, int y, int w, int h, bool lleno) {
  for (int i = 0; i < w; i++)
    for (int j = 0; j < h; j++)
      if (lleno || !i || !j || i == w - 1 || j == h - 1) punto(x + i, y + j);
}
void TrincaPantalla::barra(uint8_t ren, int p) {
  if (ren < 1 || ren > 8) return;
  int y = (ren - 1) * 8;
  p = constrain(p, 0, 100);
  for (int i = 0; i < 128; i++)
    for (int j = 0; j < 8; j++) punto(i, y + j, false);
  rectangulo(0, y, 128, 7);
  rectangulo(2, y + 2, 124 * p / 100, 3, true);
}

// --------------------------------------------------------------------- LCD
void TrincaLCD::medio(uint8_t v) {
  uint8_t d[2] = {(uint8_t)(v | _luz | 0x04), (uint8_t)(v | _luz)};
  trinca::escribir(_dir, d, 2);
}
void TrincaLCD::enviar(uint8_t v, bool dato) {
  medio((v & 0xF0) | dato);
  medio((uint8_t)(v << 4) | dato);
}
bool TrincaLCD::iniciar() {
  uint8_t n = _luz;
  if (!trinca::escribir(_dir, &n, 1)) {
    if (_dir != 0x27) return false;
    _dir = 0x3F;  // la otra dirección común de estos adaptadores
    if (!trinca::escribir(_dir, &n, 1)) {
      _dir = 0x27;
      Serial.println("Trincabot: no encuentro la pantalla LCD en el puerto I2C.");
      return false;
    }
  }
  _listo = true;
  delay(50);
  for (int i = 0; i < 3; i++) {
    medio(0x30);
    delay(5);
  }
  medio(0x20);
  enviar(0x28, false);
  enviar(0x0C, false);
  enviar(0x06, false);
  borrar();
  return true;
}
void TrincaLCD::borrar() {
  if (!_listo && !iniciar()) return;
  enviar(0x01, false);
  delay(2);
}
void TrincaLCD::luz(bool si) {
  _luz = si ? 0x08 : 0;
  if (_listo) trinca::escribir(_dir, &_luz, 1);
}
void TrincaLCD::escribir(uint8_t ren, const String &txt) {
  if (!_listo && !iniciar()) return;
  if (ren < 1 || ren > 4) return;
  static const uint8_t F[] = {0x00, 0x40, 0x00, 0x40};
  enviar(0x80 | (F[ren - 1] + (ren > 2 ? _col : 0)), false);
  const char *p = txt.c_str();
  for (int i = 0; i < _col; i++) {
    uint8_t c = *p ? siguiente(p) : ' ';
    switch (c) {  // la LCD no trae tildes en su memoria
      case 0xE1: case 0xC1: c = c == 0xE1 ? 'a' : 'A'; break;
      case 0xE9: case 0xC9: c = c == 0xE9 ? 'e' : 'E'; break;
      case 0xED: case 0xCD: c = c == 0xED ? 'i' : 'I'; break;
      case 0xF3: case 0xD3: c = c == 0xF3 ? 'o' : 'O'; break;
      case 0xFA: case 0xFC: c = 'u'; break;
      case 0xDA: case 0xDC: c = 'U'; break;
      case 0xF1: c = 0xEE; break;
      case 0xD1: c = 'N'; break;
      case 0xB0: c = 0xDF; break;
      default: if (c > 127) c = '?';
    }
    enviar(c, true);
  }
}
