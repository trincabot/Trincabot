// Brujula QMC5883L o HMC5883L en un puerto I2C, lejos de los motores
// Abre Herramientas > Monitor serie a 115200
#include <Trincabot.h>

TrincaBrujula brujula;

void setup() {
  Trincabot.iniciar();
  Serial.println("Gira la tarjeta en circulos durante 10 segundos");
  brujula.calibrar();
}

void loop() {
  Serial.print("Rumbo: ");
  Serial.print(brujula.grados());
  Serial.println(" grados (0 = norte)");
  delay(200);
}
