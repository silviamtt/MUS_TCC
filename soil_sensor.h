#pragma once

void soilSensorInit();

int readSoilRaw();

int rawToPercent(int raw, int dryVal, int wetVal);

bool isSoilDry(int percent, int threshold);

void printMoisture(int percent, int threshold);
