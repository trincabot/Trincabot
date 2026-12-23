// Humedad del suelo en el pin 36
// Muchos sensores dan un numero MENOR cuando la tierra esta mojada
// Abre Herramientas > Monitor serie a 115200
#include <Trincabot.h>

TrincaSuelo tierra(36);

void setup() {
  Trincabot.iniciar();
}

void loop() {
  Serial.print("Lectura: ");
  Serial.print(tierra.porcentaje());
  Serial.println(" %");
  delay(300);
}
