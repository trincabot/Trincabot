// Sensor de movimiento PIR en el pin 33
// Dale un minuto para calentar al encenderlo
// Abre Herramientas > Monitor serie a 115200
#include <Trincabot.h>

TrincaPIR movimiento(33);

void setup() {
  Trincabot.iniciar();
}

void loop() {
  if (movimiento.detecta()) {
    Serial.println("Se movio algo");
    TrincaNeo1.rojo(HIGH);
  } else {
    Serial.println("Quieto");
    TrincaNeo1.verde(HIGH);
  }
  delay(150);
}
