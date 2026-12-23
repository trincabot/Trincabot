// Maneja el robot con un control de PS4
// Necesita la version 3.x de las placas esp32 (Herramientas > Placa > Gestor de placas)
// Escribe la direccion que tiene guardada tu control (se ve con SixaxisPairTool)
#include <Trincabot.h>
#include <TrincaPS4.h>

TrincaPS4 mando;

void setup() {
  Trincabot.iniciar();
  mando.iniciar("01:02:03:04:05:06");
}

void loop() {
  if (mando.equis()) TrincaNeo1.verde(HIGH);
  if (mando.circulo()) TrincaNeo1.rojo(HIGH);
  mando.manejar();
  delay(5);
}
