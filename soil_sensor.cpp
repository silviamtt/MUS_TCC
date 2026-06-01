#include "soil_sensor.h"
#include "config.h"
#include <Arduino.h>

void soilSensorInit() {
    analogReadResolution(12);
    pinMode(SENSOR_POWER_PIN, OUTPUT);
    digitalWrite(SENSOR_POWER_PIN, LOW);
}

int readSoilRaw() {
    digitalWrite(SENSOR_POWER_PIN, HIGH);
    delay(SENSOR_WARMUP_MS);
    int value = analogRead(SOIL_AO_PIN);
    digitalWrite(SENSOR_POWER_PIN, LOW);
    return value;
}

int rawToPercent(int raw, int dryVal, int wetVal) {
    int pct = map(raw, dryVal, wetVal, 0, 100);
    return constrain(pct, 0, 100);
}

bool isSoilDry(int percent, int threshold) {
    return percent < threshold;
}

void printMoisture(int percent, int threshold) {
    Serial.print("Umidade do solo: ");
    Serial.print(percent);
    Serial.println(" %");
    if (isSoilDry(percent, threshold)) {
        Serial.println("⚠ Solo seco — irrigação necessária.");
    }
}
