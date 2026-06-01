#include "thingspeak_client.h"
#include "config.h"
#include <WiFi.h>

bool thingspeakSend(const char* apiKey, int moisturePercent) {
    if (strlen(apiKey) == 0) {
        Serial.println("ThingSpeak: API key não configurada.");
        return false;
    }

    WiFiClient client;
    if (!client.connect(THINGSPEAK_HOST, THINGSPEAK_PORT)) {
        Serial.println("ThingSpeak: falha na conexão.");
        return false;
    }

    String url = "/update?api_key=";
    url += apiKey;
    url += "&field1=";
    url += String(moisturePercent);

    client.print("GET " + url + " HTTP/1.1\r\n");
    client.print("Host: ");
    client.print(THINGSPEAK_HOST);
    client.print("\r\nConnection: close\r\n\r\n");

    unsigned long timeout = millis();
    while (client.connected() && !client.available()) {
        if (millis() - timeout > 5000) {
            Serial.println("ThingSpeak: timeout.");
            client.stop();
            return false;
        }
    }

    while (client.available()) {
        client.read();
    }
    client.stop();

    Serial.println("ThingSpeak: dado enviado.");
    return true;
}
