// Muestra que hay conectado en los puertos I2C
// Abre Herramientas > Monitor serie a 115200
#include <Trincabot.h>

void setup() {
  Trincabot.iniciar();
}

void loop() {
  Trincabot.buscarI2C();
  Serial.println();
  delay(3000);
}
