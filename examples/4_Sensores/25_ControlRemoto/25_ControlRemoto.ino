// Receptor infrarrojo en el pin 33 y un control remoto de los kits
// Abre Herramientas > Monitor serie a 115200 para ver el codigo de cada tecla
#include <Trincabot.h>

TrincaRemoto remoto(33);

void setup() {
  Trincabot.iniciar();
  remoto.iniciar();
}

void loop() {
  if (remoto.hayTecla()) {
    Serial.print("Tecla: ");
    Serial.println(remoto.tecla());
  }
}
