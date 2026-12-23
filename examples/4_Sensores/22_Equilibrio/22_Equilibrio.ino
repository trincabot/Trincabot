// Acelerometro y giroscopio MPU6050 en un puerto I2C
// Abre Herramientas > Monitor serie a 115200
#include <Trincabot.h>

TrincaMPU equilibrio;

void setup() {
  Trincabot.iniciar();
  equilibrio.calibrarGiro();  // con la tarjeta quieta
}

void loop() {
  if (equilibrio.leer()) {
    Serial.print("Inclinacion X: ");
    Serial.print(equilibrio.inclinacionX());
    Serial.print("   Y: ");
    Serial.println(equilibrio.inclinacionY());
  } else {
    Serial.println("Revisa el MPU6050");
  }
  delay(100);
}
