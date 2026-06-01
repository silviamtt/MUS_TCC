#include "persistence.h"
#include "config.h"
#include <EEPROM.h>

void persistenceInit() {
    EEPROM.begin(EEPROM_SIZE);
}

bool loadSettings(Settings& s) {
    uint16_t magic;
    EEPROM.get(EEPROM_MAGIC_ADDR, magic);
    if (magic != EEPROM_MAGIC_VALUE) {
        return false;
    }

    EEPROM.get(EEPROM_THRESHOLD_ADDR, s.alertThreshold);
    EEPROM.get(EEPROM_DRY_VALUE_ADDR, s.dryValue);
    EEPROM.get(EEPROM_WET_VALUE_ADDR, s.wetValue);

    for (int i = 0; i < 33; i++)
        s.wifiSsid[i] = EEPROM.read(EEPROM_SSID_ADDR + i);
    s.wifiSsid[32] = '\0';

    for (int i = 0; i < 65; i++)
        s.wifiPass[i] = EEPROM.read(EEPROM_PASS_ADDR + i);
    s.wifiPass[64] = '\0';

    for (int i = 0; i < 33; i++)
        s.thingspeakKey[i] = EEPROM.read(EEPROM_TS_KEY_ADDR + i);
    s.thingspeakKey[32] = '\0';

    for (int i = 0; i < 65; i++)
        s.emailTo[i] = EEPROM.read(EEPROM_EMAIL_TO_ADDR + i);
    s.emailTo[64] = '\0';

    for (int i = 0; i < 65; i++)
        s.emailFrom[i] = EEPROM.read(EEPROM_EMAIL_FROM_ADDR + i);
    s.emailFrom[64] = '\0';

    for (int i = 0; i < 65; i++)
        s.emailPass[i] = EEPROM.read(EEPROM_EMAIL_PASS_ADDR + i);
    s.emailPass[64] = '\0';

    s.deepSleepEnabled = EEPROM.read(EEPROM_DS_ENABLED_ADDR) == 1;
    EEPROM.get(EEPROM_EMAIL_INTERVAL_ADDR, s.emailIntervalMin);
    if (s.emailIntervalMin <= 0) s.emailIntervalMin = DEFAULT_EMAIL_INTERVAL_MIN;

    return true;
}

void saveSettings(const Settings& s) {
    uint16_t magic = EEPROM_MAGIC_VALUE;
    EEPROM.put(EEPROM_MAGIC_ADDR, magic);
    EEPROM.put(EEPROM_THRESHOLD_ADDR, s.alertThreshold);
    EEPROM.put(EEPROM_DRY_VALUE_ADDR, s.dryValue);
    EEPROM.put(EEPROM_WET_VALUE_ADDR, s.wetValue);

    for (int i = 0; i < 33; i++)
        EEPROM.write(EEPROM_SSID_ADDR + i, s.wifiSsid[i]);

    for (int i = 0; i < 65; i++)
        EEPROM.write(EEPROM_PASS_ADDR + i, s.wifiPass[i]);

    for (int i = 0; i < 33; i++)
        EEPROM.write(EEPROM_TS_KEY_ADDR + i, s.thingspeakKey[i]);

    for (int i = 0; i < 65; i++)
        EEPROM.write(EEPROM_EMAIL_TO_ADDR + i, s.emailTo[i]);

    for (int i = 0; i < 65; i++)
        EEPROM.write(EEPROM_EMAIL_FROM_ADDR + i, s.emailFrom[i]);

    for (int i = 0; i < 65; i++)
        EEPROM.write(EEPROM_EMAIL_PASS_ADDR + i, s.emailPass[i]);

    EEPROM.write(EEPROM_DS_ENABLED_ADDR, s.deepSleepEnabled ? 1 : 0);
    EEPROM.put(EEPROM_EMAIL_INTERVAL_ADDR, s.emailIntervalMin);

    EEPROM.commit();
}
