#include "INA226.h"
#include <math.h>

INA226::INA226(I2C_HandleTypeDef *hi2c,
               uint8_t address)
{
    _hi2c = hi2c;
    _address = address;

    _current_LSB = 0;
    _maxCurrent = 0;
    _shunt = 0;
    _error = 0;
}

bool INA226::isConnected()
{
    return HAL_I2C_IsDeviceReady(
        _hi2c,
        _address << 1,
        3,
        100
    ) == HAL_OK;
}

bool INA226::begin()
{
    return isConnected();
}

uint16_t INA226::_readRegister(uint8_t reg)
{
    uint8_t data[2] = {0};

    _error = 0;

    HAL_StatusTypeDef status =
        HAL_I2C_Mem_Read(
            _hi2c,
            _address << 1,
            reg,
            I2C_MEMADD_SIZE_8BIT,
            data,
            2,
            100
        );

    if (status != HAL_OK)
    {
        _error = -1;
        return 0;
    }

    return ((uint16_t)data[0] << 8)
            | data[1];
}

bool INA226::_writeRegister(uint8_t reg,
                             uint16_t value)
{
    uint8_t data[2];

    data[0] = value >> 8;
    data[1] = value & 0xFF;

    _error = 0;

    HAL_StatusTypeDef status =
        HAL_I2C_Mem_Write(
            _hi2c,
            _address << 1,
            reg,
            I2C_MEMADD_SIZE_8BIT,
            data,
            2,
            100
        );

    if (status != HAL_OK)
    {
        _error = -1;
        return false;
    }

    return true;
}

float INA226::getBusVoltage()
{
    uint16_t value =
        _readRegister(INA226_BUS_VOLTAGE);

    return value * 0.00125f;
}

float INA226::getShuntVoltage()
{
    int16_t value =
        (int16_t)_readRegister(
            INA226_SHUNT_VOLTAGE
        );

    return value * 0.0000025f;
}

float INA226::getCurrent()
{
    int16_t value =
        (int16_t)_readRegister(INA226_CURRENT);

    return value * _current_LSB;
}

float INA226::getPower()
{
    uint16_t value =
        _readRegister(INA226_POWER);

    return value * 25.0f * _current_LSB;
}

bool INA226::setMaxCurrentShunt(float maxCurrent,
                                float shunt)
{
    if (maxCurrent <= 0 || shunt <= 0)
        return false;

    if (maxCurrent * shunt > 0.08190f)
        return false;

    _current_LSB = maxCurrent / 32768.0f;

    float calibration =
        0.00512f / (_current_LSB * shunt);

    while (calibration > 32767.0f)
    {
        _current_LSB *= 2.0f;
        calibration =
            0.00512f / (_current_LSB * shunt);
    }

    if (calibration < 1.0f)
        return false;

    uint16_t cal = (uint16_t)roundf(calibration);

    if (!_writeRegister(INA226_CALIBRATION, cal))
        return false;

    _maxCurrent = _current_LSB * 32768.0f;
    _shunt = shunt;

    return true;
}

bool INA226::setAverage(uint8_t avg)
{
    if (avg > 7)
        return false;

    uint16_t config =
        _readRegister(INA226_CONFIGURATION);

    config &= ~0x0E00;
    config |= (avg << 9);

    return _writeRegister(
        INA226_CONFIGURATION, config
    );
}

bool INA226::setMode(uint8_t mode)
{
    if (mode > 7)
        return false;

    uint16_t config =
        _readRegister(INA226_CONFIGURATION);

    config &= ~0x0007;
    config |= mode;

    return _writeRegister(
        INA226_CONFIGURATION, config
    );
}

bool INA226::reset()
{
    _current_LSB = 0;
    _maxCurrent = 0;
    _shunt = 0;

    return _writeRegister(
        INA226_CONFIGURATION, 0x8000
    );
}

uint8_t INA226::getAddress()
{
    return _address;
}

int INA226::getLastError()
{
    int error = _error;
    _error = 0;
    return error;
}