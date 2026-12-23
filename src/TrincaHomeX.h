// Control Home X por Bluetooth BLE. Necesita la librería NimBLE-Arduino
//   #include <TrincaHomeX.h>     TrincaHomeX mando;
#pragma once
#include "TrincaBLE.h"
#include "TrincaFormatos.h"

class TrincaHomeX : public TrincaMandoBLE {
 protected:
  // Las direcciones de los Home X empiezan por 03:25
  bool esMio(const NimBLEAdvertisedDevice *d) override { return dir(d).compare(0, 6, "03:25:") == 0; }
  bool directo() override { return true; }
  unsigned long limite() override { return 400; }  // envía datos todo el tiempo
  const char *nombreControl() override { return "un Home X"; }
  void recibir(const uint8_t *d, size_t n) override {
    TrincaEstado e;
    if (trinca::leerHomeX(d, n, e)) guardar(e);
  }
};
