// Celda de carga con HX711: DT en 33 y SCK en 5
// Abre Herramientas > Monitor serie a 115200
#include <Trincabot.h>

TrincaBalanza balanza(33, 5);

void setup() {
  Trincabot.iniciar();
  Serial.println("Quita todo el peso");
  delay(2000);
  balanza.ponerCero();
  Serial.println("Pon un peso de 100 gramos");
  delay(5000);
  balanza.calibrar(100);
}

void loop() {
  Serial.print(balanza.gramos());
  Serial.println(" g");
  delay(300);
}
