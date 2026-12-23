// ESP32-S3 con el puente H rojo de 3 cables por motor (PWM, IN1, IN2)
// En Herramientas > Placa elige ESP32S3 Dev Module
#include <Trincabot.h>

void setup() {
  Trincabot.iniciar(TRINCA_OTRA);
  // PWM, IN1, IN2 del lado izquierdo y luego del derecho
  Trincabot.puenteH(13, 39, 38, 14, 36, 37);
  TrincaMotor2.invertir();
}

void loop() {
  Trincabot.adelante(70);
  delay(1000);
  Trincabot.parar();
  delay(1000);
}
