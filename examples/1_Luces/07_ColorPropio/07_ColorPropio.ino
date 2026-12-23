// Mezcla tu propio color y cambia el brillo (Trincabot V4)
#include <Trincabot.h>

void setup() {
  Trincabot.iniciar();
}

void loop() {
  TrincaNeo1.color(255, 80, 0);  // rojo, verde y azul: de 0 a 255

  for (int b = 0; b <= 100; b += 5) {
    TrincaNeo1.brillo(b);
    TrincaNeo1.color(255, 80, 0);
    delay(40);
  }
}
