#include "wifi_manager.h"
#include "config.h"
#include <WiFi.h>
#include <DNSServer.h>
#include <ESPmDNS.h>
#include <esp_mac.h>

static DNSServer dnsServer;
static bool apMode = false;
static bool mdnsPending = false;
static char hostname[10] = "";  // "mus-xxxx\0"

static void buildHostname() {
    uint8_t mac[6];
    esp_read_mac(mac, ESP_MAC_WIFI_STA);
    snprintf(hostname, sizeof(hostname), "mus-%02x%02x", mac[4], mac[5]);
}

bool wifiConnect(const char* ssid, const char* password) {
    if (strlen(ssid) == 0) {
        Serial.println("WiFi: SSID não configurado.");
        return false;
    }

    static bool eventRegistered = false;
    if (!eventRegistered) {
        WiFi.onEvent([](WiFiEvent_t event, WiFiEventInfo_t info) {
            mdnsPending = true;
        }, ARDUINO_EVENT_WIFI_STA_GOT_IP);
        eventRegistered = true;
    }

    Serial.print("WiFi: conectando a ");
    Serial.println(ssid);

    WiFi.mode(WIFI_STA);
    buildHostname();
    WiFi.setHostname(hostname); 
    WiFi.begin(ssid, password);

    unsigned long start = millis();
    while (WiFi.status() != WL_CONNECTED) {
        if (millis() - start > WIFI_TIMEOUT_MS) {
            Serial.println("WiFi: timeout na conexão.");
            return false;
        }
        delay(250);
    }

    WiFi.setSleep(false);

    apMode = false;
    Serial.print("WiFi: conectado — IP ");
    Serial.println(WiFi.localIP());
    Serial.print("Endereço mDNS: http://");
    Serial.print(hostname);
    Serial.println(".local");
    return true;
}

void wifiStartAP() {
    buildHostname();  

    char apName[10];
    snprintf(apName, sizeof(apName), "MUS-%s", hostname + 4);
    for (char* p = apName + 4; *p; p++) *p = toupper((unsigned char)*p);

    WiFi.mode(WIFI_AP);
    WiFi.softAP(apName);
    apMode = true;

    dnsServer.start(53, "*", WiFi.softAPIP());

    Serial.print("WiFi AP iniciado (");
    Serial.print(apName);
    Serial.print(") — IP ");
    Serial.println(WiFi.softAPIP());
    Serial.println("Captive portal ativo.");

    wifiStartMDNS();
}

bool wifiIsConnected() {
    return WiFi.status() == WL_CONNECTED;
}

bool wifiIsAP() {
    return apMode;
}

void wifiHandleDNS() {
    if (apMode) {
        dnsServer.processNextRequest();
    }
    if (mdnsPending) {
        mdnsPending = false;
        wifiStartMDNS();
    }
}

void wifiStartMDNS() {
    buildHostname();
    MDNS.end(); 
    if (MDNS.begin(hostname)) {
        MDNS.addService("http", "tcp", 80);
        Serial.print("mDNS iniciado: http://");
        Serial.print(hostname);
        Serial.println(".local");
    } else {
        Serial.println("mDNS: falha ao iniciar.");
    }
}

const char* wifiGetHostname() {
    if (hostname[0] == '\0') {
        buildHostname();
    }
    return hostname;
}
