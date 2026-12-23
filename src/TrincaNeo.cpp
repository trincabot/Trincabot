#include "Trincabot.h"

struct ColorTrinca {
  const char *n;
  uint8_t r, g, b;
};
static const ColorTrinca COLORES[] = {
    {"rojo", 255, 0, 0},      {"verde", 0, 255, 0},    {"azul", 0, 0, 255},     {"amarillo", 255, 170, 0},
    {"naranja", 255, 70, 0},  {"morado", 140, 0, 255}, {"rosado", 255, 30, 100}, {"celeste", 0, 200, 255},
    {"blanco", 255, 255, 255}, {"negro", 0, 0, 0},     {"apagado", 0, 0, 0},
};
bool TrincaNeo::buscarColor(const char *n, uint8_t &r, uint8_t &g, uint8_t &b) {
  for (auto &c : COLORES)
    if (n && !strcasecmp(n, c.n)) {
      r = c.r, g = c.g, b = c.b;
      return true;
    }
  return false;
}
bool TrincaNeo::cantidad(uint16_t luces) {
  if (luces < 1 || luces > 300) return false;
  uint8_t *d = (uint8_t *)calloc(luces, 3);
  if (!d) return false;
  free(_datos);
  _datos = d;
  _n = luces;
  return true;
}
void TrincaNeo::brillo(uint8_t p) { _brillo = p > 100 ? 100 : p; }
void TrincaNeo::pixel(uint16_t i, uint8_t r, uint8_t g, uint8_t b) {
  if (!_datos && !cantidad(_n)) return;
  if (i < 1 || i > _n) return;
  uint8_t *p = _datos + (i - 1) * 3;
  p[0] = g, p[1] = r, p[2] = b;  // las WS2812 reciben verde, rojo, azul
}
void TrincaNeo::pixel(uint16_t i, const char *n) {
  uint8_t r, g, b;
  if (buscarColor(n, r, g, b)) pixel(i, r, g, b);
}
void TrincaNeo::color(uint8_t r, uint8_t g, uint8_t b) {
  for (uint16_t i = 1; i <= _n; i++) pixel(i, r, g, b);
  mostrar();
}
void TrincaNeo::color(const char *n) {
  uint8_t r, g, b;
  if (buscarColor(n, r, g, b)) color(r, g, b);
  else {
    Serial.printf("Trincabot: no conozco el color \"%s\"\n", n ? n : "");
    Trincabot.verColores();
  }
}
void TrincabotClase::verColores(Print &s) {
  s.print("Colores: ");
  for (auto &c : COLORES)
    if (c.r || c.g || c.b) s.printf("%s ", c.n);
  s.println("");
}
bool TrincaNeo::preparar() {
  if (_listo) return true;
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  _listo = rmtInit(_pin, RMT_TX_MODE, RMT_MEM_NUM_BLOCKS_1, 10000000);  // pasos de 100 ns
#else
  rmt_obj_t *o = rmtInit(_pin, RMT_TX_MODE, RMT_MEM_64);
  if (o) rmtSetTick(o, 100);
  _rmt = o;
  _listo = o;
#endif
  return _listo;
}
void TrincaNeo::mostrar() {
  // en la V3 estos pines son de los motores, un led y el buzzer
  if (Trincabot.tarjeta() != TRINCA_V4) return;
  if (!_datos && !cantidad(_n)) return;
  if (!preparar()) return;
  size_t bits = _n * 24, k = 0;
  rmt_data_t *d = (rmt_data_t *)malloc(bits * sizeof(rmt_data_t));
  if (!d) return;
  for (uint16_t i = 0; i < _n * 3; i++) {
    uint8_t v = (uint16_t)_datos[i] * _brillo / 100;
    for (int b = 7; b >= 0; b--, k++) {
      bool uno = v >> b & 1;
      d[k].level0 = 1;
      d[k].duration0 = uno ? 8 : 4;
      d[k].level1 = 0;
      d[k].duration1 = uno ? 4 : 8;
    }
  }
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  rmtWrite(_pin, d, bits, RMT_WAIT_FOR_EVER);
#else
  rmtWriteBlocking((rmt_obj_t *)_rmt, d, bits);
#endif
  free(d);
  delayMicroseconds(300);  // pausa para que las luces muestren el color
}
// Conectores y luces de la V4
TrincaNeo TrincaNeo1(4), TrincaNeo2(14), TrincaNeo3(32), TrincaNeo4(19);
TrincaNeo &trincaNeo1 = TrincaNeo1, &trincaNeo2 = TrincaNeo2, &trincaNeo3 = TrincaNeo3, &trincaNeo4 = TrincaNeo4;
