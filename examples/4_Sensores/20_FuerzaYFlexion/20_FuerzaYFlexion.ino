// Sensor de fuerza o de flexion en el pin 36
// La tarjeta V4 ya trae la resistencia de 10k: conectalo entre el pin y GND
// Abre Herramientas > Monitor serie a 115200
#include <Trincabot.h>

TrincaFuerza fuerza(36);

void setup() {
  Trincabot.iniciar();
}

void loop() {
  Serial.print("Lectura: ");
  Serial.print(fuerza.porcentaje());
  Serial.println(" %");
  delay(100);
}
