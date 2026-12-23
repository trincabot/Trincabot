// Robot que esquiva obstaculos. HC-SR04: TRIG en 5 y ECHO en 33
// El ECHO sale a 5 V: usa un divisor de voltaje o un HC-SR04P a 3.3 V
#include <Trincabot.h>

TrincaUltrasonico ojos(5, 33);

void setup() {
  Trincabot.iniciar();
}

void loop() {
  if (ojos.hayObstaculo(20)) {  // a menos de 20 cm
    Trincabot.colores("rojo");
    Trincabot.atras(60);
    delay(400);
    Trincabot.derecha(60);
    delay(350);
  } else {
    Trincabot.colores("verde");
    Trincabot.adelante(60);
  }
  delay(50);
}
