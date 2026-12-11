
#include "SHT30Sensors.h"
#include "Debug.h"
#include <Wire.h>

float sht30Temperature = 0.0;
float sht30Humidity = 0.0;
bool sht30Valid = false;

// --------------------------------------------------
// CRC8 calculation
// --------------------------------------------------

uint8_t calculateCRC8(const uint8_t *data, uint8_t length)
{
    uint8_t crc = 0xFF;

    for (uint8_t i = 0; i < length; i++)
    {
        crc ^= data[i];

        for (uint8_t bit = 0; bit < 8; bit++)
        {
            if (crc & 0x80)
            {
                crc = (crc << 1) ^ 0x31;
            }
            else
            {
                crc <<= 1;
            }
        }
    }

    return crc;
}

// --------------------------------------------------
// Initialization
// --------------------------------------------------

bool initSHT30()
{
    LOG("Initializing SHT30...");

    Wire.begin();

    // Soft reset
    Wire.beginTransmission(SHT30_ADDRESS);
    Wire.write(0x30);
    Wire.write(0xA2);

    if (Wire.endTransmission() != 0)
    {
        LOG("SHT30 not found.");
        sht30Valid = false;
        return false;
    }

    delay(2);

    if (readSHT30())
    {
        LOG("SHT30 initialized successfully.");
        return true;
    }

    LOG("SHT30 initialization failed.");
    return false;
}

// --------------------------------------------------
// Read sensor
// --------------------------------------------------

bool readSHT30()
{
    // High repeatability, no clock stretching
    Wire.beginTransmission(SHT30_ADDRESS);
    Wire.write(0x24);
    Wire.write(0x00);

    if (Wire.endTransmission() != 0)
    {
        LOG("SHT30 command failed.");
        sht30Valid = false;
        return false;
    }

    delay(20);

    // Request six bytes
    uint8_t received =
        Wire.requestFrom((uint8_t)SHT30_ADDRESS, (uint8_t)6);

    if (received != 6)
    {
        LOG("SHT30 read failed.");
        sht30Valid = false;
        return false;
    }

    uint8_t data[6];

    for (uint8_t i = 0; i < 6; i++)
    {
        data[i] = Wire.read();
    }

    // Validate CRC
    if (calculateCRC8(data, 2) != data[2])
    {
        LOG("SHT30 temperature CRC error.");
        sht30Valid = false;
        return false;
    }

    if (calculateCRC8(data + 3, 2) != data[5])
    {
        LOG("SHT30 humidity CRC error.");
        sht30Valid = false;
        return false;
    }

    // Convert raw measurements
    uint16_t rawTemperature =
        ((uint16_t)data[0] << 8) | data[1];

    uint16_t rawHumidity =
        ((uint16_t)data[3] << 8) | data[4];

    sht30Temperature =
        -45.0 + (175.0 * rawTemperature / 65535.0);

    sht30Humidity =
        100.0 * rawHumidity / 65535.0;

    sht30Valid = true;

    LOGP("SHT30 Temperature: ");
    LOG(sht30Temperature);

    LOGP("SHT30 Humidity: ");
    LOG(sht30Humidity);

    return true;
}
