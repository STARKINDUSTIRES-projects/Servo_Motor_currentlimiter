#ifndef INA226_H
#define INA226_H

#include "stm32f4xx_hal.h"

// INA226 Registers
#define INA226_CONFIGURATION     0x00
#define INA226_SHUNT_VOLTAGE     0x01
#define INA226_BUS_VOLTAGE       0x02
#define INA226_POWER             0x03
#define INA226_CURRENT           0x04
#define INA226_CALIBRATION       0x05
#define INA226_MASK_ENABLE       0x06
#define INA226_ALERT_LIMIT       0x07
#define INA226_MANUFACTURER      0xFE
#define INA226_DIE_ID            0xFF

class INA226
{
private:

    I2C_HandleTypeDef *_hi2c;
    uint8_t _address;

    float _current_LSB;
    float _maxCurrent;
    float _shunt;

    int _error;

    uint16_t _readRegister(uint8_t reg);
    bool _writeRegister(uint8_t reg, uint16_t value);

public:

    INA226(I2C_HandleTypeDef *hi2c,
           uint8_t address = 0x40);

    bool begin();
    bool isConnected();

    float getBusVoltage();
    float getShuntVoltage();
    float getCurrent();
    float getPower();

    bool setMaxCurrentShunt(float maxCurrent,
                            float shunt);

    bool setAverage(uint8_t avg);
    bool setMode(uint8_t mode);
    bool reset();

    uint8_t getAddress();
    int getLastError();
};

#endif