// Seguidor de linea con sensores en 34, 39 y 36 (izquierda, centro, derecha)
#include <Trincabot.h>

TrincaLinea linea(34, 39, 36);

void setup() {
  Trincabot.iniciar();
  // linea.lecturaInvertida();  // si tu sensor da un valor MENOR sobre el negro
  Trincabot.colores("amarillo");
  linea.calibrar(3000);         // pasa el robot a mano sobre la linea durante 3 segundos
  Trincabot.colores("verde");
  delay(1000);
}

void loop() {
  int error = linea.posicion();  // -100 izquierda, 0 centro, 100 derecha
  int giro = error * 40 / 100;
  Trincabot.mover(45 + giro, 45 - giro);
}
