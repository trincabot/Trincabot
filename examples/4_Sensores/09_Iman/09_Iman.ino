// Sensor magnetico (efecto Hall o reed switch) en el pin 33
// Abre Herramientas > Monitor serie a 115200
#include <Trincabot.h>

TrincaIman iman(33);

void setup() {
  Trincabot.iniciar();
}

void loop() {
  if (iman.detecta()) {
    Serial.println("Hay un iman");
    TrincaNeo1.rojo(HIGH);
  } else {
    Serial.println("Sin iman");
    TrincaNeo1.verde(HIGH);
  }
  delay(150);
}
