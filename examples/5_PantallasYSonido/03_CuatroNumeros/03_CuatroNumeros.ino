// Pantalla de 4 numeros TM1637: CLK en 5 y DIO en 33
#include <Trincabot.h>

TrincaNumeros numeros(5, 33);

void setup() {
  Trincabot.iniciar();
}

void loop() {
  for (int i = 0; i < 100; i++) {
    numeros.mostrar(i);
    delay(100);
  }
}
