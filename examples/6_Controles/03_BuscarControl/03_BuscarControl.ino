// Muestra la direccion de los controles Bluetooth cercanos (Home X y Xbox)
// Enciende el control y abre Herramientas > Monitor serie a 115200
#include <Trincabot.h>
#include <TrincaHomeX.h>

TrincaHomeX mando;

void setup() {
  Trincabot.iniciar();
}

void loop() {
  mando.buscar(5);  // busca durante 5 segundos
  Serial.println();
  delay(1000);
}
