// Control Xbox Series o Xbox One con Bluetooth BLE. Necesita la librería NimBLE-Arduino
// La primera vez deja presionado el botón de emparejar hasta que la X parpadee rápido
//   #include <TrincaXbox.h>     TrincaXbox mando;
#pragma once
#include "TrincaBLE.h"
#include "TrincaFormatos.h"

class TrincaXbox : public TrincaMandoBLE {
 protected:
  bool esMio(const NimBLEAdvertisedDevice *d) override {
    return nombre(d).find("Xbox") != std::string::npos && (esHID(d) || nombre(d).find("Controller") != std::string::npos);
  }
  bool seguro() override { return true; }  // la Xbox exige emparejar
  const char *nombreControl() override { return "un control Xbox"; }
  void recibir(const uint8_t *d, size_t n) override {
    TrincaEstado e;
    if (trinca::leerXbox(d, n, e)) guardar(e);
  }
};
