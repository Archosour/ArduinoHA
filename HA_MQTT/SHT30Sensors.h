
#ifndef SHT30SENSORS_H
#define SHT30SENSORS_H

#include <Arduino.h>

#define SHT30_ADDRESS 0x44

extern float sht30Temperature;
extern float sht30Humidity;
extern bool sht30Valid;

bool initSHT30();
bool readSHT30();

#endif
