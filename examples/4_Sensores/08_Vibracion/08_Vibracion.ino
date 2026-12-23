// Sensor de vibracion o golpe en el pin 33
// Abre Herramientas > Monitor serie a 115200
#include <Trincabot.h>

TrincaVibracion golpe(33);

void setup() {
  Trincabot.iniciar();
}

void loop() {
  if (golpe.detecta()) {
    Serial.println("Golpe");
    TrincaNeo1.rojo(HIGH);
  } else {
    Serial.println("Quieto");
    TrincaNeo1.verde(HIGH);
  }
  delay(150);
}
