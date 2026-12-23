// Luz en lux con el BH1750 en un puerto I2C
// Abre Herramientas > Monitor serie a 115200
#include <Trincabot.h>

TrincaLux luz;

void setup() {
  Trincabot.iniciar();
}

void loop() {
  Serial.print("Luz: ");
  Serial.print(luz.lux());
  Serial.println(" lux");
  delay(300);
}
