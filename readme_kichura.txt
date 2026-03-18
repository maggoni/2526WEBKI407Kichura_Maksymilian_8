Hardware (Апаратне забезпечення)
Microcontroller(всі лаби): ESP32 Dev Module (30-pin).

Sensor (Lab 3): TCS34725 RGB Color Sensor (I2C).

Peripheral(лаба 2): Integrated LED (GPIO 2).

Interface(3 лаба): I2C (SDA: GPIO 21, SCL: GPIO 22).


Libraries (Програмні бібліотеки)
Лабораторна 1 (Static Web-Server):

WiFi.h — підключення до мережі.

WebServer.h — обробка HTTP-запитів.

LittleFS.h — робота з файловою системою.

Лабораторна 2 (REST API & JSON):

ArduinoJson.h — парсинг та генерація JSON-пакетів.

WebServer.h — реалізація API-ендпоінтів.

Лабораторна 3 (WebSockets & TCS34725):

ESPAsyncWebServer.h — асинхронний сервер.

AsyncTCP.h — база для асинхронних протоколів.

Adafruit_TCS34725.h — драйвер датчика кольору.

Wire.h — робота з шиною I2C.

SPI.h — необхідна залежність для Adafruit BusIO.

Лабораторна 4 (Captive Portal):

DNSServer.h — перехоплення DNS-запитів.

Preferences.h — збереження SSID/пароля в енергонезалежну пам'ять.

Лабораторна 5 (HTTPS & Security):

HTTPSServer.hpp — реалізація TLS-сервера (порт 443).

SSLCert.hpp — генерація та керування сертифікатами RSA.