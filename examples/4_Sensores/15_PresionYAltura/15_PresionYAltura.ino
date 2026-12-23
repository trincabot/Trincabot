// BMP280 o BME280 en un puerto I2C
// Abre Herramientas > Monitor serie a 115200
#include <Trincabot.h>

TrincaPresion sensor;

void setup() {
  Trincabot.iniciar();
}

void loop() {
  Serial.print(sensor.temperatura());
  Serial.print(" C   ");
  Serial.print(sensor.presion());
  Serial.print(" hPa   ");
  Serial.print(sensor.altura());
  Serial.println(" m");  // con un BME280 tambien: sensor.humedad()
  delay(500);
}
