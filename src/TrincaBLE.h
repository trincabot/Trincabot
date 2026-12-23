// Controles Bluetooth BLE: Home X y Xbox. Usa la librería NimBLE-Arduino (h2zero)
#pragma once
#include "TrincaControl.h"
#include <NimBLEDevice.h>
#if defined(__has_include)
#if __has_include("NimBLEAttribute.h")
#define TRINCA_NIMBLE2 1  // NimBLE-Arduino 2.x
#endif
#endif

class TrincaMandoBLE : public TrincaControl {
 public:
  // Sin dirección se conecta al control más cercano. Con varios robots en el
  // salón escribe la dirección de cada control: mando.iniciar("03:25:...");
  void iniciar(const char *mac = nullptr) {
    unico() = this;
    if (mac) _mac = minuscula(mac);
    if (_iniciado) return;
    _iniciado = true;
    NimBLEDevice::init("");
#ifdef TRINCA_NIMBLE2
    NimBLEDevice::setPower(9);
#else
    NimBLEDevice::setPower(ESP_PWR_LVL_P9);
#endif
    if (seguro()) NimBLEDevice::setSecurityAuth(true, false, false);
    conectar();
  }
  bool conectado() override {
    if (!_c || !_c->isConnected() || !_hay) return false;
    return !limite() || millis() - _ultimo < limite();
  }
  void atender() override {
    if (!_iniciado || (_c && _c->isConnected())) return;
    if (_hay) {
      _hay = false;
      Trincabot.parar();
      Serial.println("Trincabot: se desconecto el control.");
    }
    if (millis() - _intento > 2000) conectar();
  }
  // Muestra los controles y aparatos BLE cercanos con su dirección
  void buscar(int segundos = 5) {
    if (!_iniciado) NimBLEDevice::init("");
    NimBLEScanResults r = escanear(segundos);
    for (int i = 0; i < (int)r.getCount(); i++) {
      const NimBLEAdvertisedDevice *d = aparato(r, i);
      Serial.printf("%s  senal %d  %s%s\n", dir(d).c_str(), nivel(d), nombre(d).c_str(), esMio(d) ? "  <- este control" : "");
    }
    Serial.printf("Encontrados: %d\n", (int)r.getCount());
    NimBLEDevice::getScan()->clearResults();
  }

 protected:
  virtual bool esMio(const NimBLEAdvertisedDevice *d) = 0;
  virtual void recibir(const uint8_t *d, size_t n) = 0;
  virtual bool seguro() { return false; }
  virtual bool directo() { return false; }
  virtual unsigned long limite() { return 0; }
  virtual const char *nombreControl() = 0;
  static std::string dir(const NimBLEAdvertisedDevice *d) {
    return minuscula(const_cast<NimBLEAdvertisedDevice *>(d)->getAddress().toString().c_str());
  }
  static std::string nombre(const NimBLEAdvertisedDevice *d) {
    return const_cast<NimBLEAdvertisedDevice *>(d)->getName();
  }
  static bool esHID(const NimBLEAdvertisedDevice *d) {
    return const_cast<NimBLEAdvertisedDevice *>(d)->isAdvertisingService(NimBLEUUID((uint16_t)0x1812));
  }
  TrincaEstado leer() override {
    portENTER_CRITICAL(&_mux);
    TrincaEstado e = _e;
    portEXIT_CRITICAL(&_mux);
    return conectado() ? e : TrincaEstado();
  }
  void guardar(const TrincaEstado &e) {
    portENTER_CRITICAL(&_mux);
    _e = e;
    _ultimo = millis();
    _hay = true;
    portEXIT_CRITICAL(&_mux);
  }

 private:
  static TrincaMandoBLE *&unico() {
    static TrincaMandoBLE *u = nullptr;
    return u;
  }
  static std::string minuscula(const char *s) {
    std::string r(s);
    for (auto &c : r) c = tolower(c);
    return r;
  }
  static int nivel(const NimBLEAdvertisedDevice *d) { return const_cast<NimBLEAdvertisedDevice *>(d)->getRSSI(); }
  static NimBLEScanResults escanear(int s) {
    NimBLEScan *e = NimBLEDevice::getScan();
    e->setActiveScan(true);
#ifdef TRINCA_NIMBLE2
    return e->getResults(s * 1000, false);
#else
    return e->start(s, false);
#endif
  }
#ifdef TRINCA_NIMBLE2
  static const NimBLEAdvertisedDevice *aparato(NimBLEScanResults &r, int i) { return r.getDevice(i); }
#else
  static const NimBLEAdvertisedDevice *aparato(NimBLEScanResults &r, int i) {
    static NimBLEAdvertisedDevice d;
    d = r.getDevice(i);
    return &d;
  }
#endif
  static void aviso(NimBLERemoteCharacteristic *, uint8_t *d, size_t n, bool) {
    if (unico()) unico()->recibir(d, n);
  }
  bool conectar() {
    Trincabot.parar();
    if (!_c) _c = NimBLEDevice::createClient();
    bool ok = false;
    if (_mac.length() && directo()) {
      Serial.printf("Trincabot: conectando con %s...\n", _mac.c_str());
      ok = _c->connect(NimBLEAddress(_mac, 0));
    } else {
      Serial.printf("Trincabot: buscando %s...\n", nombreControl());
      NimBLEScanResults r = escanear(3);
      int mejor = -999, cual = -1;
      for (int i = 0; i < (int)r.getCount(); i++) {
        const NimBLEAdvertisedDevice *d = aparato(r, i);
        if (_mac.length() ? dir(d) != _mac : !esMio(d)) continue;
        if (nivel(d) > mejor) mejor = nivel(d), cual = i;
      }
      if (cual >= 0) {
        NimBLEAddress q = const_cast<NimBLEAdvertisedDevice *>(aparato(r, cual))->getAddress();
        Serial.printf("Trincabot: encontrado %s\n", q.toString().c_str());
        ok = _c->connect(q);
      }
      NimBLEDevice::getScan()->clearResults();
    }
    if (ok && seguro()) ok = _c->secureConnection();
    if (ok) ok = suscribir();
    if (ok) Serial.println("Trincabot: control conectado.");
    else {
      if (_c->isConnected()) _c->disconnect();
      Serial.println("Trincabot: no se pudo conectar. Enciende el control; vuelvo a intentar.");
    }
    _intento = millis();
    return ok;
  }
  bool suscribir() {
    if (!_c->discoverAttributes()) return false;
    bool ok = false;
#ifdef TRINCA_NIMBLE2
    for (auto s : _c->getServices())
      for (auto c : s->getCharacteristics())
#else
    for (auto s : *_c->getServices())
      for (auto c : *s->getCharacteristics())
#endif
        if (c->canNotify() && c->subscribe(true, aviso)) ok = true;
    return ok;
  }
  NimBLEClient *_c = nullptr;
  std::string _mac;
  TrincaEstado _e;
  portMUX_TYPE _mux = portMUX_INITIALIZER_UNLOCKED;
  volatile unsigned long _ultimo = 0;
  unsigned long _intento = 0;
  volatile bool _hay = false;
  bool _iniciado = false;
};
