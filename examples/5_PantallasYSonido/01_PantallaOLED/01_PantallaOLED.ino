// OLED de 128 x 64 (SSD1306) en un puerto I2C
#include <Trincabot.h>

TrincaPantalla pantalla;
int cuenta = 0;

void setup() {
  Trincabot.iniciar();
  pantalla.escribir(1, "¡Hola, Trincabot!");  // renglones del 1 al 8
}

void loop() {
  pantalla.escribir(4, "Cuenta: " + String(cuenta));
  pantalla.barra(6, cuenta % 101);  // 0 a 100
  pantalla.mostrar();
  cuenta++;
  delay(200);
}
