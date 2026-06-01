#pragma once
#include <stdint.h>

const int SOIL_AO_PIN = 34;  
const int SENSOR_POWER_PIN = 32;  

const unsigned long SENSOR_WARMUP_MS = 100;

const int DRY_VALUE = 4095;   
const int WET_VALUE = 1500;   

const unsigned long READ_INTERVAL_MS       = 2000;        
const unsigned long THINGSPEAK_INTERVAL_MS = 300000;     
const unsigned long WIFI_TIMEOUT_MS        = 15000;      

const unsigned long DS_WINDOW_MS  = 10000;               
const unsigned long DS_SLEEP_US   = 300000000UL;

const int DEFAULT_ALERT_THRESHOLD_PCT = 30;

const char* const THINGSPEAK_HOST = "api.thingspeak.com";
const int THINGSPEAK_PORT = 80;

const int SMTP_PORT = 465;
const char* const SMTP_HOST = "smtp.gmail.com";

const int EEPROM_SIZE = 512;
const int EEPROM_MAGIC_ADDR      = 0;    
const int EEPROM_THRESHOLD_ADDR  = 2;    
const int EEPROM_SSID_ADDR       = 6;    
const int EEPROM_PASS_ADDR       = 39;  
const int EEPROM_TS_KEY_ADDR     = 104;  
const int EEPROM_EMAIL_TO_ADDR   = 137;  
const int EEPROM_EMAIL_FROM_ADDR = 202;  
const int EEPROM_EMAIL_PASS_ADDR = 267;  
const int EEPROM_DRY_VALUE_ADDR  = 332;  
const int EEPROM_WET_VALUE_ADDR  = 336; 
const int EEPROM_DS_ENABLED_ADDR      = 340;  
const int EEPROM_EMAIL_INTERVAL_ADDR  = 341;  
const uint16_t EEPROM_MAGIC_VALUE = 0xA5B4;

const int DEFAULT_EMAIL_INTERVAL_MIN = 60;
