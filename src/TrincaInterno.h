// Uso interno: PWM igual en las versiones 2.x y 3.x del paquete esp32
#pragma once
#include <Arduino.h>
#include <Wire.h>
namespace trinca {
constexpr uint8_t SDA_PIN = 21, SCL_PIN = 22;
// canales PWM. El ESP32 tiene 16; el S3 y el C3, menos
#if CONFIG_IDF_TARGET_ESP32
constexpr uint8_t CANAL_SERVO = 8, SERVOS = 4, CANAL_BUZZER = 12;
#else
constexpr uint8_t CANAL_SERVO = 4, SERVOS = 2, CANAL_BUZZER = 6;
#endif
void i2c();
bool pwm(uint8_t pin, uint8_t canal, uint32_t frecuencia, uint8_t bits);
void duty(uint8_t pin, uint8_t canal, uint32_t valor);
bool escribir(uint8_t dir, const uint8_t *datos, size_t n);
bool leer(uint8_t dir, uint8_t registro, uint8_t *datos, size_t n);
inline bool escribir1(uint8_t dir, uint8_t registro, uint8_t valor) {
  uint8_t d[2] = {registro, valor};
  return escribir(dir, d, 2);
}
}  // namespace trinca
