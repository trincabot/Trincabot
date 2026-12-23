// Termometro sumergible DS18B20 en el pin 15
// Pon una resistencia de 4.7k entre DATA y 3.3 V
// Abre Herramientas > Monitor serie a 115200
#include <Trincabot.h>

TrincaTermometro agua(15);

void setup() {
  Trincabot.iniciar();
}

void loop() {
  Serial.print("Temperatura: ");
  Serial.print(agua.temperatura());
  Serial.println(" C");
  delay(300);
}
