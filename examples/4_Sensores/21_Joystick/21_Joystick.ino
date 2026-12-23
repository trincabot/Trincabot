// Joystick analogico: X en 36, Y en 39 y boton en 5
// Abre Herramientas > Monitor serie a 115200
#include <Trincabot.h>

TrincaJoystick palanca(36, 39, 5);

void setup() {
  Trincabot.iniciar();
  palanca.calibrar();  // sin tocarla
}

void loop() {
  Serial.print(palanca.x());  // -100 a 100
  Serial.print("  ");
  Serial.print(palanca.y());
  Serial.println(palanca.presionado() ? "  boton" : "");
  delay(100);
}
