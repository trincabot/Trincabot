// Modulo de rele en el pin 5
// Practicalo con cargas de bajo voltaje, nunca con el tomacorriente
#include <Trincabot.h>

TrincaRele rele(5);  // si el tuyo se activa con HIGH: rele(5, false)

void setup() {
  Trincabot.iniciar();
  rele.apagar();
}

void loop() {
  rele.encender();
  delay(1000);
  rele.apagar();
  delay(1000);
}
