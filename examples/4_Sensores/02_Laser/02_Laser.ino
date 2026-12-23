// Distancia precisa con el laser VL53L0X en un puerto I2C
// Abre Herramientas > Monitor serie a 115200
#include <Trincabot.h>

TrincaLaser laser;

void setup() {
  Trincabot.iniciar();
}

void loop() {
  Serial.print("Distancia: ");
  Serial.print(laser.cm());
  Serial.println(" cm (-1 = no ve nada)");
  delay(100);
}
