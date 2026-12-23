// Distancia con el HC-SR04: TRIG en 5 y ECHO en 33
// El ECHO sale a 5 V: usa un divisor de voltaje o un HC-SR04P a 3.3 V
// Abre Herramientas > Monitor serie a 115200
#include <Trincabot.h>

TrincaUltrasonico ojos(5, 33);

void setup() {
  Trincabot.iniciar();
}

void loop() {
  Serial.print("Distancia: ");
  Serial.print(ojos.cm());
  Serial.println(" cm (-1 = no ve nada)");
  delay(300);
}
