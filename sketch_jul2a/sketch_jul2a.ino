#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BME680.h>
#include <BH1750.h>
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>

// ==== Capteurs ====
Adafruit_BME680 bme;
BH1750 lightMeter;

// ==== UUID BLE ====
#define SERVICE_UUID        "4fafc201-1fb5-459e-8fcc-c5c9c331914b"
#define CHARACTERISTIC_UUID "beb5483e-36e1-4688-b7f5-ea07361b26a8"

BLEServer* pServer = NULL;
BLECharacteristic* pCharacteristic = NULL;

void setup() {
  Serial.begin(115200);

  // Init capteurs I2C
  Wire.begin();
  if (!lightMeter.begin()) {
    Serial.println("❌ Erreur BH1750 !");
  } else {
    Serial.println("✅ BH1750 OK");
  }

  if (!bme.begin()) {
    Serial.println("❌ Erreur BME680 !");
    while (1);
  } else {
    Serial.println("✅ BME680 OK");
  }

  bme.setTemperatureOversampling(BME680_OS_8X);
  bme.setHumidityOversampling(BME680_OS_2X);
  bme.setPressureOversampling(BME680_OS_4X);
  bme.setIIRFilterSize(BME680_FILTER_SIZE_3);
  bme.setGasHeater(320, 150);

  // Init BLE
  BLEDevice::init("ESP32-BLE-Capteurs");
  pServer = BLEDevice::createServer();
  BLEService *pService = pServer->createService(SERVICE_UUID);

  pCharacteristic = pService->createCharacteristic(
                      CHARACTERISTIC_UUID,
                      BLECharacteristic::PROPERTY_READ |
                      BLECharacteristic::PROPERTY_NOTIFY
                    );
  pCharacteristic->addDescriptor(new BLE2902());

  pService->start();

  // Démarrer la pub
  BLEAdvertising *pAdvertising = BLEDevice::getAdvertising();
  pAdvertising->addServiceUUID(SERVICE_UUID);
  pAdvertising->start();

  Serial.println("🔵 BLE en attente de connexion…");
}

void loop() {
  if (!bme.performReading()) {
    Serial.println("Erreur lecture BME680");
    return;
  }

  float temperature = bme.temperature;
  float humidite = bme.humidity;
  float pression = bme.pressure / 100.0;
  float gaz = bme.gas_resistance / 1000.0;
  float lux = lightMeter.readLightLevel();

  String data = "T=" + String(temperature, 2) +
                " H=" + String(humidite, 2) +
                " P=" + String(pression, 2) +
                " G=" + String(gaz, 2) +
                " L=" + String(lux, 2);

  pCharacteristic->setValue(data.c_str());
  pCharacteristic->notify();

  Serial.println(data);

  delay(5000);
}
