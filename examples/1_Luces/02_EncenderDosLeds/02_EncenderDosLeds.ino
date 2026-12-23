// Enciende dos LED, cada uno de un color (Trincabot V4)
#include <Trincabot.h>

void setup() {
  Trincabot.iniciar();
  TrincaNeo1.verde(HIGH);
  TrincaNeo2.rojo(HIGH);
}

void loop() {
}
