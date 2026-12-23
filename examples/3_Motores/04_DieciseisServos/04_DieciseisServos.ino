// Modulo PCA9685 en un puerto I2C. Alimenta los servos aparte
#include <Trincabot.h>

TrincaServos16 servos;

void setup() {
  Trincabot.iniciar();
}

void loop() {
  for (int s = 1; s <= 16; s++) servos.angulo(s, 30);
  delay(1000);
  for (int s = 1; s <= 16; s++) servos.angulo(s, 150);
  delay(1000);
}
