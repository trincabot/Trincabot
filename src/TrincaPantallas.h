// Pantallas de Trincabot por el puerto I2C
#pragma once
#include <Arduino.h>

// OLED de 128 x 64 (SSD1306): 8 renglones de 16 letras, con tildes y ñ
class TrincaPantalla {
 public:
  explicit TrincaPantalla(uint8_t direccion = 0x3C) : _dir(direccion) {}
  bool iniciar();
  void borrar();
  void escribir(uint8_t renglon, const String &texto, uint8_t columna = 1, uint8_t tamano = 1);  // desde 1
  void escribir(uint8_t renglon, float numero, uint8_t decimales = 1) { escribir(renglon, String(numero, (unsigned int)decimales)); }
  void punto(int x, int y, bool encendido = true);
  void linea(int x0, int y0, int x1, int y1);
  void rectangulo(int x, int y, int ancho, int alto, bool lleno = false);
  void barra(uint8_t renglon, int porcentaje);
  void mostrar();  // envía a la pantalla lo dibujado con punto, linea, rectangulo o barra

 private:
  bool orden(const uint8_t *c, size_t n);
  uint8_t _dir;
  bool _listo = false;
  uint8_t _b[1024] = {0};
};

// LCD de 16 x 2 o 20 x 4 con adaptador I2C
class TrincaLCD {
 public:
  explicit TrincaLCD(uint8_t direccion = 0x27, uint8_t columnas = 16) : _dir(direccion), _col(columnas) {}
  bool iniciar();
  void borrar();
  void escribir(uint8_t renglon, const String &texto);  // renglón 1, 2...
  void luz(bool si);

 private:
  void medio(uint8_t v);
  void enviar(uint8_t v, bool dato);
  uint8_t _dir, _col, _luz = 0x08;
  bool _listo = false;
};
