// LCD de 16 x 2 con adaptador I2C
#include <Trincabot.h>

TrincaLCD lcd;

void setup() {
  Trincabot.iniciar();
  lcd.escribir(1, "Hola, Trincabot");
}

void loop() {
  lcd.escribir(2, "Tiempo: " + String(millis() / 1000) + " s");
  delay(1000);
}
