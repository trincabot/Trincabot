// Potenciometro en el pin 36
// Abre Herramientas > Monitor serie a 115200
#include <Trincabot.h>

TrincaPotenciometro perilla(36);

void setup() {
  Trincabot.iniciar();
}

void loop() {
  Serial.print("Perilla: ");
  Serial.print(perilla.porcentaje());
  Serial.println(" %");
  delay(100);
}
