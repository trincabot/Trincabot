// Sensor de llama en el pin 39. Un adulto debe acompanar la prueba
// Abre Herramientas > Monitor serie a 115200
#include <Trincabot.h>

TrincaLlama llama(39);

void setup() {
  Trincabot.iniciar();
}

void loop() {
  if (llama.detecta()) {
    Serial.println("Fuego");
    TrincaNeo1.rojo(HIGH);
  } else {
    Serial.println("Sin fuego");
    TrincaNeo1.verde(HIGH);
  }
  delay(150);
}
