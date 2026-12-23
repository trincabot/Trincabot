// Sensor infrarrojo de obstaculos en el pin 39
// Abre Herramientas > Monitor serie a 115200
#include <Trincabot.h>

TrincaInfrarrojo infrarrojo(39);  // si tu sensor da 1 al detectar: (39, false)

void setup() {
  Trincabot.iniciar();
}

void loop() {
  if (infrarrojo.detecta()) {
    Serial.println("Hay algo al frente");
    TrincaNeo1.rojo(HIGH);
  } else {
    Serial.println("Libre");
    TrincaNeo1.verde(HIGH);
  }
  delay(150);
}
