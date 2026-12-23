// Microfono analogico en el pin 36
// Abre Herramientas > Monitor serie a 115200
#include <Trincabot.h>

TrincaSonido microfono(36);

void setup() {
  Trincabot.iniciar();
}

void loop() {
  Serial.print("Sonido: ");
  Serial.print(microfono.leer());
  Serial.println("");
  delay(30);
}
