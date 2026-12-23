// Enciende los 4 LED de la tarjeta, uno por uno (Trincabot V4)
#include <Trincabot.h>

void setup() {
  Trincabot.iniciar();
}

void loop() {
  TrincaNeo1.verde(HIGH);
  delay(400);
  TrincaNeo2.rojo(HIGH);
  delay(400);
  TrincaNeo3.azul(HIGH);
  delay(400);
  TrincaNeo4.amarillo(HIGH);
  delay(1000);

  Trincabot.apagarLuces();
  delay(500);
}
