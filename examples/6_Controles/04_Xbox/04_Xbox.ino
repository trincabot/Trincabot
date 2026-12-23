// Maneja el robot con un control Xbox Series o Xbox One con Bluetooth
// La primera vez deja presionado el boton de emparejar hasta que parpadee rapido
#include <Trincabot.h>
#include <TrincaXbox.h>

TrincaXbox mando;

void setup() {
  Trincabot.iniciar();
  mando.iniciar();  // o mando.iniciar("0c:35:26:11:22:33") con la direccion de tu control
}

void loop() {
  mando.atender();
  if (mando.a()) TrincaNeo1.verde(HIGH);
  if (mando.b()) TrincaNeo1.rojo(HIGH);
  mando.manejar();
  delay(5);
}
