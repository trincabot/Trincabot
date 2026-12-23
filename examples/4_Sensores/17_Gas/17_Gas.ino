// Sensor de gas MQ-2 o MQ-135 en el pin 36
// Su salida puede llegar a 5 V: usa un divisor de voltaje
// Es para aprender: no reemplaza una alarma de gas certificada
// Abre Herramientas > Monitor serie a 115200
#include <Trincabot.h>

TrincaGas gas(36);

void setup() {
  Trincabot.iniciar();
}

void loop() {
  Serial.print("Gas: ");
  Serial.print(gas.porcentaje());
  Serial.println(" %");
  delay(300);
}
