#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <LittleFS.h>
#include <ArduinoJson.h>

const char* ssid = "TP-LINK2020";
const char* password = "maks1234";
const int SYSTEM_LED = 2; // Вбудований LED

WebServer server(80);

void setup() {
    Serial.begin(115200);
    pinMode(SYSTEM_LED, OUTPUT);
    LittleFS.begin();

    WiFi.begin(ssid, password);
    while (WiFi.status() != WL_CONNECTED) delay(500);
    Serial.println("\n[SECURE_IP]: " + WiFi.localIP().toString());

    // Root route
    server.on("/", HTTP_GET, [](){
        File f = LittleFS.open("/index.html", "r");
        server.streamFile(f, "text/html");
        f.close();
    });

    // REST API Endpoint
    server.on("/api/v1/system", HTTP_POST, [](){
        if (server.hasArg("plain")) {
            JsonDocument doc;
            DeserializationError err = deserializeJson(doc, server.arg("plain"));
            
            if (!err) {
                int powerState = doc["power"];
                digitalWrite(SYSTEM_LED, powerState ? HIGH : LOW);
                server.send(200, "application/json", "{\"status\":\"executed\"}");
                Serial.printf("Command received. Power state: %s\n", powerState ? "ON" : "OFF");
            } else {
                server.send(400, "application/json", "{\"status\":\"fail\"}");
            }
        }
    });

    server.begin();
}

void loop() {
    server.handleClient();
}