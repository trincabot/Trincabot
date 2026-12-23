// Un LED comun con su resistencia de 220 ohmios en el pin 5
// En la V3, los LED de la tarjeta estan en 23, 13 y 4
#include <Trincabot.h>

TrincaLed led(5);

void setup() {
  Trincabot.iniciar();
}

void loop() {
  led.encender();
  delay(500);
  led.apagar();
  delay(500);
}
