// Maneja el robot con el control Home X
// Palanca izquierda: avanzar. Palanca derecha: girar
#include <Trincabot.h>
#include <TrincaHomeX.h>

TrincaHomeX mando;

void setup() {
  Trincabot.iniciar();
  mando.iniciar();
  // Con varios robots en el salon, escribe la direccion de cada control:
  // mando.iniciar("03:25:00:11:22:33");
  // Para saber la direccion abre el ejemplo 03_BuscarControl
}

void loop() {
  mando.atender();
  mando.manejar();
  delay(5);
}
