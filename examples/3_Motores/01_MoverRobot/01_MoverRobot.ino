// Robot de 4 motores. Pruebalo primero con las ruedas en el aire
// Para la Trincabot V3 escribe: Trincabot.iniciar(TRINCA_V3);
#include <Trincabot.h>

void setup() {
  Trincabot.iniciar();
  // Motores 3 y 4 a la izquierda, 1 y 2 a la derecha. Si los tuyos van distinto:
  // Trincabot.lados(izquierda, izquierda, derecha, derecha);
  // Si una rueda gira al reves: TrincaMotor3.invertir();
  delay(2000);
}

void loop() {
  Trincabot.adelante(70);  // velocidad de 0 a 100
  delay(1000);
  Trincabot.derecha(60);
  delay(500);
  Trincabot.izquierda(60);
  delay(500);
  Trincabot.atras(70);
  delay(1000);
  Trincabot.parar();
  delay(2000);
}
