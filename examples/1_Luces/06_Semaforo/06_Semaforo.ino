// Semaforo con tres LED de la tarjeta (Trincabot V4)
#include <Trincabot.h>

void setup() {
  Trincabot.iniciar();
}

void loop() {
  TrincaNeo1.verde(HIGH);
  delay(4000);
  TrincaNeo1.verde(LOW);

  TrincaNeo2.amarillo(HIGH);
  delay(1500);
  TrincaNeo2.amarillo(LOW);

  TrincaNeo3.rojo(HIGH);
  delay(4000);
  TrincaNeo3.rojo(LOW);
}
