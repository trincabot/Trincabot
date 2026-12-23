// Fotorresistencia en el pin 36
// Abre Herramientas > Monitor serie a 115200
#include <Trincabot.h>

TrincaLDR luz(36);

void setup() {
  Trincabot.iniciar();
}

void loop() {
  Serial.print("Luz: ");
  Serial.print(luz.porcentaje());
  Serial.println(" %");
  delay(300);
}
