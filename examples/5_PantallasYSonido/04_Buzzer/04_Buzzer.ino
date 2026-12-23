// Buzzer. La V3 lo trae en el pin 32; en la V4 conecta uno en el pin 5
#include <Trincabot.h>

TrincaBuzzer buzzer(5);  // V3: TrincaBuzzer buzzer(32);

void setup() {
  Trincabot.iniciar();
  buzzer.inicio();
  delay(1000);
  buzzer.alegria();  // Himno a la alegria
}

void loop() {
  buzzer.nota("do", 400);
  buzzer.nota("re", 400);
  buzzer.nota("mi", 400);
  delay(2000);
}
