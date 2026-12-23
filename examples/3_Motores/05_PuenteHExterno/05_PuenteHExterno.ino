// ESP32 con un puente H de 2 cables por motor (DRV8833, L9110...)
#include <Trincabot.h>

void setup() {
  Trincabot.iniciar(TRINCA_OTRA);
  // motor izquierdo, motor izquierdo, motor derecho, motor derecho
  Trincabot.puenteH(26, 25, 33, 32);
}

void loop() {
  Trincabot.adelante(70);
  delay(1000);
  Trincabot.parar();
  delay(1000);
}
