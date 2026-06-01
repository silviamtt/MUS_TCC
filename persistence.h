#pragma once

#include <Arduino.h>

struct Settings {
    int alertThreshold;
    int dryValue;
    int wetValue;
    char wifiSsid[33];
    char wifiPass[65];
    char thingspeakKey[33];
    char emailTo[65];
    char emailFrom[65];
    char emailPass[65];
    bool deepSleepEnabled;
    int emailIntervalMin;
};

void persistenceInit();

bool loadSettings(Settings& s);

void saveSettings(const Settings& s);




