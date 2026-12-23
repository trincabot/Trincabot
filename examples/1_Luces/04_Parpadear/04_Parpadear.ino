// Un LED que prende y apaga (Trincabot V4)
#include <Trincabot.h>

void setup() {
  Trincabot.iniciar();
}

void loop() {
  TrincaNeo1.azul(HIGH);
  delay(500);
  TrincaNeo1.azul(LOW);
  delay(500);
}
