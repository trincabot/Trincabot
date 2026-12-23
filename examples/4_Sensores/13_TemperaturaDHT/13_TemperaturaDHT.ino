// Temperatura y humedad con un DHT11 en el pin 15
// Abre Herramientas > Monitor serie a 115200
#include <Trincabot.h>

TrincaDHT clima(15);  // para un DHT22: TrincaDHT clima(15, 22);

void setup() {
  Trincabot.iniciar();
}

void loop() {
  Serial.print("Temperatura: ");
  Serial.print(clima.temperatura());
  Serial.print(" C   Humedad: ");
  Serial.print(clima.humedad());
  Serial.println(" %");
  delay(2000);
}
