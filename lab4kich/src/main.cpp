#include <Arduino.h>
#include <WiFi.h>
#include <DNSServer.h>
#include <WebServer.h>
#include <LittleFS.h>
#include <Preferences.h>

const byte DNS_PORT = 53;
IPAddress apIP(192, 168, 1, 1);
DNSServer dnsServer;
WebServer server(80);
Preferences preferences;

void setup() {
    Serial.begin(115200);
    LittleFS.begin();

    // 1. Налаштування точки доступу (Access Point)
    WiFi.mode(WIFI_AP);
    WiFi.softAPConfig(apIP, apIP, IPAddress(255, 255, 255, 0));
    WiFi.softAP("Obsidian_VIP_Node_Kichura");

    // 2. Запуск DNS сервера для Captive Portal
    dnsServer.start(DNS_PORT, "*", apIP);

    // 3. Обробка маршрутів сервера
    server.on("/", HTTP_GET, []() {
        File file = LittleFS.open("/index.html", "r");
        server.streamFile(file, "text/html");
        file.close();
    });

    server.on("/save", HTTP_POST, []() {
        String ssid = server.arg("ssid");
        String pass = server.arg("pass");
        
        // Зберігаємо дані в енергонезалежну пам'ять
        preferences.begin("system-conf", false);
        preferences.putString("ssid", ssid);
        preferences.putString("pass", pass);
        preferences.end();

        server.send(200, "text/html", "<h2 style='color:#d4af37; background:#050505; text-align:center; padding-top:100px;'>SYSTEM REBOOTING...</h2>");
        delay(2000);
        ESP.restart();
    });

    // Редирект для Captive Portal
    server.onNotFound([]() {
        server.sendHeader("Location", String("http://") + apIP.toString(), true);
        server.send(302, "text/plain", "");
    });

    server.begin();
    Serial.println("Obsidian Portal is online.");
}

void loop() {
    dnsServer.processNextRequest();
    server.handleClient();
}