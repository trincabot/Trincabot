// Sensor de color TCS34725 en un puerto I2C. La luz TrincaNeo1 imita el color
// Abre Herramientas > Monitor serie a 115200
#include <Trincabot.h>

TrincaColor sensor;

void setup() {
  Trincabot.iniciar();
}

void loop() {
  const char *color = sensor.nombre();
  Serial.println(color);
  if (strcmp(color, "sin sensor") != 0) TrincaNeo1.color(color);
  delay(300);
}
