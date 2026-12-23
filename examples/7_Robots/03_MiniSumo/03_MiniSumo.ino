// Mini sumo: busca al rival y no se sale del dojo
// HC-SR04 en 5 y 33, y sensores de linea en 34 (izquierda) y 36 (derecha)
// Dojo negro con borde blanco
#include <Trincabot.h>

TrincaUltrasonico ojos(5, 33);
TrincaLinea borde(34, 36);

void setup() {
  Trincabot.iniciar();
  borde.lineaBlanca();
  Trincabot.colores("amarillo");
  delay(5000);  // los 5 segundos del reglamento
}

void loop() {
  if (borde.enLinea(1)) {
    Trincabot.atras(90);
    delay(250);
    Trincabot.derecha(80);
    delay(250);
  } else if (borde.enLinea(2)) {
    Trincabot.atras(90);
    delay(250);
    Trincabot.izquierda(80);
    delay(250);
  } else if (ojos.hayObstaculo(50)) {
    Trincabot.adelante(100);
  } else {
    Trincabot.derecha(45);
  }
}
