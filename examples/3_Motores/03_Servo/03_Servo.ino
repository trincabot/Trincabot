// Servo en el pin 5
#include <Trincabot.h>

TrincaServo brazo(5);

void setup() {
  Trincabot.iniciar();
}

void loop() {
  brazo.angulo(0);
  delay(800);
  brazo.angulo(90);
  delay(800);
  brazo.angulo(180);
  delay(800);
}
