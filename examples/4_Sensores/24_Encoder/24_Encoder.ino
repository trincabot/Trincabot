// Encoder de un motor: canal A en 33 y canal B en 15
// Abre Herramientas > Monitor serie a 115200
#include <Trincabot.h>

TrincaEncoder rueda(33, 15);

void setup() {
  Trincabot.iniciar();
  rueda.iniciar();
}

void loop() {
  Serial.print(rueda.pulsos());
  Serial.print(" pulsos   ");
  Serial.print(rueda.vueltas(20));  // 20 pulsos por vuelta: cambialo por el de tu encoder
  Serial.println(" vueltas");
  delay(200);
}
