#pragma once

#include "persistence.h"

// Inicializa o servidor web na porta 80
void webServerInit(Settings& settings, int& currentMoisture, int& currentRaw, unsigned long& dsWindowEnd);

void webServerHandle();
