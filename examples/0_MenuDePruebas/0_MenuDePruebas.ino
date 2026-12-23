// Elige que probar sin cambiar el programa
// Abre Herramientas > Monitor serie a 115200, escribe un numero y presiona Enter
#include <Trincabot.h>

TrincaUltrasonico ojos(5, 33);
TrincaServo brazo(5);
const char *colores[] = {"rojo", "verde", "azul", "amarillo", "naranja", "morado", "rosado", "celeste", "blanco"};

void menu() {
  Serial.println();
  Serial.println("===== TRINCABOT: elige una prueba =====");
  Serial.println(" 1. Encender un LED");
  Serial.println(" 2. Encender dos LED");
  Serial.println(" 3. Ver todos los colores");
  Serial.println(" 4. Probar los TrincaPin 1 a 16");
  Serial.println(" 5. Mover los motores uno por uno (ruedas en el aire)");
  Serial.println(" 6. Mover el robot (ruedas en el aire)");
  Serial.println(" 7. Ver que hay en los puertos I2C");
  Serial.println(" 8. Leer los pines 34, 35, 36 y 39");
  Serial.println(" 9. Ultrasonido (TRIG 5, ECHO 33)");
  Serial.println("10. Servo en el pin 5");
  Serial.println("11. Ver todo lo que trae la libreria");
  Serial.println(" 0. Apagar todo");
}

void probar(int n) {
  if (n == 1) {
    TrincaNeo1.verde(HIGH);
  } else if (n == 2) {
    TrincaNeo1.verde(HIGH);
    TrincaNeo2.rojo(HIGH);
  } else if (n == 3) {
    for (const char *c : colores) {
      Serial.println(c);
      Trincabot.colores(c);
      delay(700);
    }
  } else if (n == 4) {
    TrincaPin *p[] = {&TrincaPin1, &TrincaPin2, &TrincaPin3, &TrincaPin4, &TrincaPin5, &TrincaPin6, &TrincaPin7, &TrincaPin8,
                      &TrincaPin9, &TrincaPin10, &TrincaPin11, &TrincaPin12, &TrincaPin13, &TrincaPin14, &TrincaPin15, &TrincaPin16};
    for (int i = 0; i < 16; i++) {
      Serial.println("TrincaPin" + String(i + 1));
      p[i]->encender();
      delay(300);
      p[i]->apagar();
    }
  } else if (n == 5) {
    TrincaMotor *m[] = {&TrincaMotor1, &TrincaMotor2, &TrincaMotor3, &TrincaMotor4};
    for (int i = 0; i < 4; i++) {
      Serial.println("Motor " + String(i + 1) + " hacia adelante");
      m[i]->mover(60);
      delay(1000);
      m[i]->parar();
      delay(500);
    }
  } else if (n == 6) {
    Serial.println("Adelante");
    Trincabot.adelante(60);
    delay(1000);
    Serial.println("Derecha");
    Trincabot.derecha(60);
    delay(1000);
    Serial.println("Izquierda");
    Trincabot.izquierda(60);
    delay(1000);
    Serial.println("Atras");
    Trincabot.atras(60);
    delay(1000);
    Trincabot.parar();
  } else if (n == 7) {
    Trincabot.buscarI2C();
  } else if (n == 8) {
    for (int pin : {34, 35, 36, 39}) Serial.println("Pin " + String(pin) + ": " + String(analogRead(pin)));
  } else if (n == 9) {
    for (int i = 0; i < 10; i++) {
      Serial.println(String(ojos.cm()) + " cm");
      delay(300);
    }
  } else if (n == 10) {
    for (int g : {0, 90, 180, 90}) {
      brazo.angulo(g);
      delay(700);
    }
    brazo.soltar();
  } else if (n == 11) {
    Trincabot.ayuda();
  } else {
    Trincabot.parar();
    Trincabot.apagarLuces();
  }
}

void setup() {
  Trincabot.iniciar();
  // Trincabot V3: Trincabot.iniciar(TRINCA_V3);
  delay(500);
  menu();
}

void loop() {
  if (Serial.available()) {
    String linea = Serial.readStringUntil('\n');
    linea.trim();
    if (linea.length()) {
      probar(linea.toInt());
      menu();
    }
  }
}
