// Enciende un LED de la tarjeta en verde (Trincabot V4)
// Cambia el color: escribe TrincaNeo1. y el editor te muestra los que hay
#include <Trincabot.h>

void setup() {
  Trincabot.iniciar();
  TrincaNeo1.verde(HIGH);
  // Para apagarlo: TrincaNeo1.verde(LOW);
  // Tambien puedes escribir: digitalWrite(TrincaNeo1, "verde", HIGH);
}

void loop() {
}
