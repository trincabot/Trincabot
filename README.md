# Trincabot para Arduino

Librería oficial en español para las tarjetas [Trincabot](https://trincabot.com) V4 y V3 (ESP32).
Las luces, motores, sensores y pantallas no necesitan ninguna otra librería.

```cpp
#include <Trincabot.h>

void setup() {
  Trincabot.iniciar();          // para la V3: Trincabot.iniciar(TRINCA_V3);
  TrincaNeo1.verde(HIGH);       // o digitalWrite(TrincaNeo1, "verde", HIGH);
  TrincaNeo2.rojo(HIGH);
}

void loop() {
}
```

Escribe `TrincaNeo1.` y el editor muestra los colores que hay: rojo, verde, azul, amarillo, naranja, morado, rosado, celeste y blanco.

## Instalación

1. Instala el [IDE de Arduino](https://www.arduino.cc/en/software).
2. En **Archivo > Preferencias > URLs adicionales** pega:
   `https://espressif.github.io/arduino-esp32/package_esp32_index.json`
3. En el **Gestor de placas** busca `esp32` e instala el de **Espressif Systems**.
4. En el **Gestor de librerías** busca `Trincabot` e instálala, o usa **Programa > Incluir librería > Añadir biblioteca .ZIP**.
5. Elige la placa **ESP32 Dev Module** y el puerto.

## Ejemplos

Están en **Archivo > Ejemplos > Trincabot**, ordenados por tema:

- **0_MenuDePruebas**: cárgalo una vez y elige qué probar escribiendo un número en el Monitor serie
- **1_Luces**: encender un LED, dos LED, semáforo, tira de luces...
- **2_TrincaPin**, **3_Motores**, **4_Sensores**, **5_PantallasYSonido**
- **6_Controles**: Home X, Xbox, PS3, PS4, celular por Bluetooth y por WiFi
- **7_Robots**: evita obstáculos, sigue línea y mini sumo

## Controles

| Control | Se incluye | Librería que usa | Placas esp32 |
|---|---|---|---|
| Home X | `TrincaHomeX.h` | NimBLE-Arduino | 2.x o 3.x |
| Xbox Series / One Bluetooth | `TrincaXbox.h` | NimBLE-Arduino | 2.x o 3.x |
| PlayStation 3 | `TrincaPS3.h` | PS3 Controller Host | 2.0.17 |
| PlayStation 4 | `TrincaPS4.h` | PS4Controller | 3.x |
| Celular Android | `TrincaBluetooth.h` | ninguna | 2.x o 3.x |
| Cualquier celular | `TrincaWifi.h` | ninguna | 2.x o 3.x |

El Gestor de librerías instala esas librerías junto con Trincabot. Si usas el ZIP, instálalas tú.
Todos los controles se usan igual: `mando.atender();` y `mando.manejar();` dentro de `loop()`, y
`mando.a()`, `mando.b()`, `mando.arriba()`, `mando.izquierdaY()`, `mando.rt()`...
PS3, PS4 y Bluetooth de Android no funcionan en el ESP32-S3.

## Qué trae

| Nombre | Para qué sirve |
|---|---|
| `Trincabot` | `adelante` `atras` `izquierda` `derecha` `mover(izq, der)` `parar` `frenar` `lados` `colores` `buscarI2C` |
| `TrincaNeo1` a `TrincaNeo4` | Luces RGB, tiras y anillos: `color` `brillo` `cantidad` `pixel` `mostrar` `apagar` |
| `TrincaPin1` a `TrincaPin16` | Pines extra del expansor I2C: `salida` `entrada` `boton` `encender` `apagar` `cambiar` `leer` `presionado` |
| `TrincaMotor1` a `TrincaMotor4` | `mover(-100 a 100)` `parar` `frenar` `invertir` |
| `TrincaServo` | `angulo(0 a 180)`, hasta 4 |
| `TrincaUltrasonico`, `TrincaLaser` | Distancia: HC-SR04 y VL53L0X |
| `TrincaLinea`, `TrincaInfrarrojo` | Línea y obstáculos |
| `TrincaDHT`, `TrincaTermometro`, `TrincaPresion` | DHT11/22, DS18B20, BMP280/BME280 |
| `TrincaLDR`, `TrincaLux`, `TrincaColor`, `TrincaLlama` | Luz, BH1750, TCS34725 y llama |
| `TrincaMPU`, `TrincaBrujula`, `TrincaEncoder` | MPU6050, QMC5883L/HMC5883L y encoder |
| `TrincaGas`, `TrincaSuelo`, `TrincaLluvia`, `TrincaSonido`, `TrincaPIR`, `TrincaVibracion`, `TrincaIman` | Entorno |
| `TrincaBoton`, `TrincaPotenciometro`, `TrincaJoystick`, `TrincaRemoto`, `TrincaFuerza`, `TrincaFlexion` | Entradas |
| `TrincaBalanza`, `TrincaCorriente` | HX711 e INA219 |
| `TrincaServo`, `TrincaServos16`, `TrincaLed`, `TrincaRele`, `TrincaBuzzer` | Salidas |
| `TrincaPantalla`, `TrincaLCD`, `TrincaNumeros` | OLED SSD1306, LCD I2C y TM1637 |

## Pines de la V4

| Nombre | GPIO |
|---|---|
| TrincaNeo1 / 2 / 3 / 4 | 4 / 14 / 32 / 19 |
| TrincaMotor1 / 2 / 3 / 4 | 25-16 / 26-17 / 27-18 / 13-23 |
| Puertos I2C | SDA 21, SCL 22 |
| TrincaPin1 a 8 | A0 a A7 del MCP23017 (dirección 0x20) |
| TrincaPin9 a 16 | B0 a B7 del MCP23017 |
| Sensores de 3,3 V | 34, 35, 36, 39 (solo entrada) |
| Otros sensores | 2, 5, 12, 15, 33 |

- TrincaPin8 y TrincaPin16 (A7 y B7): úsalos solo como salida, como recomienda el fabricante del MCP23017.
- Los pines del ESP32 y los TrincaPin trabajan a 3,3 V. No les conectes señales de 5 V.
- Motores 3 y 4 a la izquierda, 1 y 2 a la derecha. Se cambia con `Trincabot.lados(...)`.
- `Trincabot.iniciar()` reserva los pines de los 4 motores.

## Otra tarjeta con puente H externo

```cpp
Trincabot.iniciar(TRINCA_OTRA);
Trincabot.puenteH(26, 25, 33, 32);           // 2 cables por motor: izquierdo y derecho
Trincabot.puenteH(13, 39, 38, 14, 36, 37);   // 3 cables por motor: PWM, IN1, IN2
```

## Licencia

MIT. El sensor láser usa código de Pololu (MIT) y ST (BSD): ver `extras/LICENCIA_VL53L0X.txt`.
Las librerías NimBLE-Arduino, PS4Controller y PS3 Controller Host tienen su propia licencia.
