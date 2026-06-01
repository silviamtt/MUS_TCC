#pragma once

bool wifiConnect(const char* ssid, const char* password);

void wifiStartAP();

bool wifiIsConnected();

bool wifiIsAP();

void wifiHandleDNS();

void wifiStartMDNS();

const char* wifiGetHostname();
