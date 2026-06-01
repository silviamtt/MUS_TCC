#include "config.h"
#include "soil_sensor.h"
#include "persistence.h"
#include "wifi_manager.h"
#include "web_server.h"
#include "thingspeak_client.h"
#include "email_alert.h"

static Settings settings;
static int currentMoisture = 0;
static int currentRaw = 0;
static unsigned long dsWindowEnd = 0;

void setup() {
    Serial.begin(115200);
    Serial.println("\n=== Monitor de Umidade do Solo ===");

    soilSensorInit();
    persistenceInit();

    if (!loadSettings(settings)) {
        Serial.println("Nenhuma configuração salva. Usando padrões.");
        settings.alertThreshold = DEFAULT_ALERT_THRESHOLD_PCT;
        settings.dryValue  = DRY_VALUE;
        settings.wetValue  = WET_VALUE;
        settings.deepSleepEnabled = false;
        settings.emailIntervalMin = DEFAULT_EMAIL_INTERVAL_MIN;
        memset(settings.wifiSsid,      0, sizeof(settings.wifiSsid));
        memset(settings.wifiPass,      0, sizeof(settings.wifiPass));
        memset(settings.thingspeakKey, 0, sizeof(settings.thingspeakKey));
        memset(settings.emailTo,       0, sizeof(settings.emailTo));
        memset(settings.emailFrom,     0, sizeof(settings.emailFrom));
        memset(settings.emailPass,     0, sizeof(settings.emailPass));
    }

    currentRaw = readSoilRaw();
    currentMoisture = rawToPercent(currentRaw, settings.dryValue, settings.wetValue);
    printMoisture(currentMoisture, settings.alertThreshold);

    if (!wifiConnect(settings.wifiSsid, settings.wifiPass)) {
        wifiStartAP();
    }

    webServerInit(settings, currentMoisture, currentRaw, dsWindowEnd);

    if (wifiIsConnected()) {
        thingspeakSend(settings.thingspeakKey, currentMoisture);
        if (isSoilDry(currentMoisture, settings.alertThreshold)) {
            sendDryAlert(settings.emailFrom, settings.emailPass,
                         settings.emailTo, currentMoisture);
        }
    }

    esp_sleep_enable_timer_wakeup(DS_SLEEP_US);
    dsWindowEnd = millis() + DS_WINDOW_MS;
}

void loop() {
    wifiHandleDNS();
    webServerHandle();

    if (settings.deepSleepEnabled && !wifiIsAP()) {
        loopDeepSleep();
    } else {
        loopReadSensor();
        loopThingSpeak();
        loopEmailAlert();
    }
}

void loopDeepSleep() {
    if (millis() < dsWindowEnd) return;

    Serial.println("Entrando em deep sleep...");
    Serial.flush();
    esp_deep_sleep_start();
}

void loopReadSensor() {
    static unsigned long lastRead = 0;
    static int lastMoisture = -1;
    if (millis() - lastRead < READ_INTERVAL_MS) return;
    lastRead = millis();

    currentRaw = readSoilRaw();
    currentMoisture = rawToPercent(currentRaw, settings.dryValue, settings.wetValue);
    if (currentMoisture != lastMoisture) {
        lastMoisture = currentMoisture;
        printMoisture(currentMoisture, settings.alertThreshold);
    }
}

void loopThingSpeak() {
    static unsigned long lastSend = 0;
    if (!wifiIsConnected()) return;
    if (millis() - lastSend < THINGSPEAK_INTERVAL_MS) return;
    lastSend = millis();

    thingspeakSend(settings.thingspeakKey, currentMoisture);
}

void loopEmailAlert() {
    static unsigned long lastCheck = 0;
    static unsigned long lastAlert = 0;
    if (!wifiIsConnected()) return;
    if (millis() - lastCheck < 30000UL) return;
    lastCheck = millis();

    if (isSoilDry(currentMoisture, settings.alertThreshold)) {
        unsigned long intervalMs = (unsigned long)settings.emailIntervalMin * 60000UL;
        if (lastAlert == 0 || millis() - lastAlert >= intervalMs) {
            sendDryAlert(settings.emailFrom, settings.emailPass,
                         settings.emailTo, currentMoisture);
            lastAlert = millis();
        }
    } else {
        lastAlert = 0;
    }
}
