// Maneja el robot desde Android con una app de Bluetooth Serial
// F adelante, B atras, L izquierda, R derecha, S parar, 0 a 9 velocidad
#include <Trincabot.h>
#include <TrincaBluetooth.h>

void otraLetra(char letra) {
  if (letra == 'X') TrincaNeo1.verde(HIGH);
  if (letra == 'x') TrincaNeo1.verde(LOW);
}

void setup() {
  Trincabot.iniciar();
  TrincaBluetooth.iniciar("Trincabot");
  TrincaBluetooth.alRecibir(otraLetra);
}

void loop() {
  TrincaBluetooth.atender();
}
