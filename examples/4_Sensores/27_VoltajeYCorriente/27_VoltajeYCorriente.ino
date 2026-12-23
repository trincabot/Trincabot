// INA219 en un puerto I2C
// Abre Herramientas > Monitor serie a 115200
#include <Trincabot.h>

TrincaCorriente medidor;

void setup() {
  Trincabot.iniciar();
}

void loop() {
  Serial.print(medidor.voltios());
  Serial.print(" V   ");
  Serial.print(medidor.miliamperios());
  Serial.println(" mA");
  delay(300);
}
