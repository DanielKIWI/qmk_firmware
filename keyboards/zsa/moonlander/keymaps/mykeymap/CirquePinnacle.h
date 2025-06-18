/*
 * Copyright (c) 2023 Brendan Doherty (2bndy5)
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */
#ifndef _CIRQUEPINNACLE_H_
#define _CIRQUEPINNACLE_H_
#include QMK_KEYBOARD_H
#include <stdint.h>
#include "i2c_master.h"
// #include "CirquePinnacle_common.h"

/** Defined constants for Pinnacle registers */
#define PINNACLE_FIRMWARE_ID    0x00
#define PINNACLE_STATUS         0x02
#define PINNACLE_SYS_CONFIG     0x03
#define PINNACLE_FEED_CONFIG_1  0x04
#define PINNACLE_FEED_CONFIG_2  0x05
#define PINNACLE_FEED_CONFIG_3  0x06
#define PINNACLE_CAL_CONFIG     0x07
#define PINNACLE_SAMPLE_RATE    0x09
#define PINNACLE_Z_IDLE         0x0A
#define PINNACLE_Z_SCALER       0x0B
#define PINNACLE_SLEEP_INTERVAL 0x0C // time of sleep until checking for finger
#define PINNACLE_SLEEP_TIMER    0x0D // time after idle mode until sleep starts
#define PINNACLE_PACKET_BYTE_0  0x12
#define PINNACLE_PACKET_BYTE_1  0x13
#define PINNACLE_ERA_VALUE      0x1B
#define PINNACLE_ERA_ADDR       0x1C
#define PINNACLE_ERA_CONTROL    0x1E
#define PINNACLE_HCO_ID         0x1F

#define PINNACLE_I2C_ADDRESS 0x2A << 1

// *************** defined Constants for bitwise configuration *****************
/**
 * Allowed symbols for configuring the Pinnacle ASIC's data
 * reporting/measurements.
 *
 * .. seealso:: `PinnacleTouch::getDataMode()`, `PinnacleTouch::setDataMode()`
 *
 * @ingroup data-mode
 */
// enum PinnacleDataMode : uint8_t
// {
//     /** Alias symbol for specifying Relative mode (AKA Mouse mode). */
//     PINNACLE_RELATIVE = 0x00,
// #if PINNACLE_ANYMEAS_SUPPORT
//     /**
//      * Alias symbol for specifying "AnyMeas" mode (raw ADC measurement).
//      *
//      * .. anymeas-limits::
//      *
//      *     Anymeas mode requires the use of a Hardware Data Ready pin.
//      *     Do not use `PINNACLE_SW_DR` as the value for the ``dataReadyPin`` parameter to
//      *     `~PinnacleTouchSPI::PinnacleTouchSPI()` or `~PinnacleTouchI2C::PinnacleTouchI2C()`
//      *     constructors.
//      */
//     PINNACLE_ANYMEAS = 0x01,
// #endif
//     /** Alias symbol for specifying Absolute mode (axis positions) */
//     PINNACLE_ABSOLUTE = 0x02,
//     /** Alias for value used to prevent operations when `~PinnacleTouch::begin()` fails. */
//     PINNACLE_ERROR = 0xFF,
// };
#define PinnacleDataMode uint8_t
#define PINNACLE_RELATIVE 0x00
#define PINNACLE_ABSOLUTE 0x02
#define PINNACLE_ERROR 0xFF

PinnacleDataMode _dataMode;
bool _intellimouse;
bool trackpad_initialized = false;


/**
 * This data structure is used for returning data reports in relative mode using
 * :cpp:expr:`PinnacleTouch::read(RelativeReport*)`.
 *
 * @ingroup relative-mode
 */
typedef struct __attribute__((packed)) 
{
    /**
     * This will always be in range [0, 7].
     *
     * The returned button data is a byte in which each bit
     * represents if a button is pressed. The bit to button order is as
     * follows:
     *
     * .. list-table::
     *     :header-rows: 1
     *     :widths: 2, 5, 10
     *
     *     * - bit position
     *       - button number
     *       - description
     *     * - 0 [LSB]
     *       - Button 1 (thought of as Left mouse button)
     *       - If ``allTaps`` parameter is passed as ``true`` when calling
     *         :cpp:func:`~PinnacleTouch::relativeModeConfig()`, a single tap will be
     *         reflected here.
     *     * - 1
     *       - Button 2 (thought of as Right mouse button)
     *       - If ``allTaps`` and ``secondaryTap`` parameters are passed as ``true``
     *         when calling :cpp:func:`~PinnacleTouch::relativeModeConfig()`, a single tap in the
     *         perspective top-left-most corner will be reflected here (secondary taps
     *         are constantly disabled if :cpp:func:`~PinnacleTouch::isHardConfigured()` returns
     *         ``true``). Note that the top-left-most corner can be perspectively moved if
     *         ``rotate90`` parameter is passed as ``true`` when calling
     *         :cpp:func:`~PinnacleTouch::relativeModeConfig()`.
     *     * - 2
     *       - Button 3 (thought of as Middle mouse or scroll wheel button)
     *       -
     */
    uint8_t buttons;// = 0;
    /** This will always be in range ``-128 <= x <= 127`` */
    int8_t x;// = 0;
    /** This will always be in range ``-128 <= y <= 127`` */
    int8_t y;// = 0;
    /**
     * This will always be in range ``-128 <= scroll <= 127``
     *
     * .. note:: In Relative/Mouse mode the scroll wheel data is only reported
     *     if the ``intellimouse`` parameter is passed as ``true`` to
     *     `PinnacleTouch::relativeModeConfig()`. Otherwise this is an empty byte as
     *     the `RelativeReport` follows the buffer structure of a mouse HID report.
     */
    int8_t scroll;// = 0;
} RelativeReport;

bool rapReadBytes(uint8_t registerAddress, uint8_t* data, uint8_t registerCount)
{
    uint8_t addrData[1] = {0};
    addrData[0] = registerAddress | 0xA0;
    i2c_status_t status;
    status = i2c_transmit(PINNACLE_I2C_ADDRESS, addrData, 1, 100);
    if (status != I2C_STATUS_SUCCESS) {
        trackpad_initialized = false;
        dprintf("rapReadBytes - i2c_transmit failed %i\r\n", status);
        return false; // error in transmission
    }
    status = i2c_receive(PINNACLE_I2C_ADDRESS, data, registerCount, 100);
    if (status != I2C_STATUS_SUCCESS) {
        trackpad_initialized = false;
        dprintf("rapReadBytes - i2c_receive failed %i\r\n", status);
        return false; // error in transmission
    }
    return true; // success
}

bool rapRead(uint8_t registerAddress, uint8_t* data)
{
    return rapReadBytes(registerAddress, data, 1);
}

void rapWrite(uint8_t registerAddress, uint8_t registerValue)
{
    i2c_status_t status = i2c_write_register(PINNACLE_I2C_ADDRESS, 0x80 | registerAddress, &registerValue, 1, 100);
    if (status != I2C_STATUS_SUCCESS) {
        trackpad_initialized = false;
        dprintf("rapWrite - i2c_write_register failed %i\r\n", status);
        return; // error in transmission
    }
    // i2c->beginTransmission(_slaveAddress);
    // i2c->write(0x80 | registerAddress);
    // i2c->write(registerValue);
    // i2c->endTransmission(true);
}

void rapWriteBytes(uint8_t registerAddress, uint8_t* registerValues, uint8_t registerCount)
{
    uint8_t complete_packet[registerCount * 2];
    for (uint16_t i = 0; i < registerCount; i++) {
        complete_packet[2 * i + 0] = 0x80 | (registerAddress + i);
        complete_packet[2 * i + 1] = registerValues[i];
    }
    i2c_status_t status = i2c_transmit(PINNACLE_I2C_ADDRESS, complete_packet, registerCount * 2, 100);
    if (status != I2C_STATUS_SUCCESS) {
        trackpad_initialized = false;
        dprintf("rapWriteBytes - i2c_transmit failed %i\r\n", status);
    }
}

void rapWriteCmd(uint8_t* sequence, uint8_t len)
{
    i2c_status_t status = i2c_transmit(PINNACLE_I2C_ADDRESS, sequence, len, 100);
    if (status != I2C_STATUS_SUCCESS) {
        trackpad_initialized = false;
        dprintf("rapWriteCmd - i2c_transmit failed %i\r\n", status);
        return; // error in transmission
    }
}

void clearStatusFlags(void)
{
    if (_dataMode <= PINNACLE_ABSOLUTE) {
        rapWrite(PINNACLE_STATUS, 0);
        wait_us(50);
        // delayMicroseconds(50);
    }
}

void feedEnabled(bool isEnabled)
{
    if (_dataMode == PINNACLE_ABSOLUTE || _dataMode == PINNACLE_RELATIVE) {
        uint8_t temp = 0;
        rapRead(PINNACLE_FEED_CONFIG_1, &temp);
        // if (static_cast<bool>(temp & 1) != isEnabled)
        if (((temp & 1) != 0) != isEnabled)
            rapWrite(PINNACLE_FEED_CONFIG_1, (temp & 0xFE) | isEnabled);
    }
}

bool isFeedEnabled(void)
{
    if (_dataMode == PINNACLE_ABSOLUTE || _dataMode == PINNACLE_RELATIVE) {
        uint8_t temp = 0;
        rapRead(PINNACLE_FEED_CONFIG_1, &temp);
        // return static_cast<bool>(temp & 1);
        return (temp & 1) != 0;
    }
    /* AnyMeas mode: "feed" is instigated by measureADC()
       & x/y tracking measurements are already disabled */
    return false;
}

void eraWrite(uint16_t registerAddress, uint8_t registerValue)
{
    bool prevFeedState = isFeedEnabled();
    if (prevFeedState) {
        feedEnabled(false); // accessing raw memory, so do this
    }
    rapWrite(PINNACLE_ERA_VALUE, registerValue);
    uint8_t buffer[2] = {(uint8_t)(registerAddress >> 8), (uint8_t)(registerAddress & 0xFF)};
    rapWriteBytes(PINNACLE_ERA_ADDR, buffer, 2);
    rapWrite(PINNACLE_ERA_CONTROL, 2); // indicate writing only 1 byte
    do {
        rapRead(PINNACLE_ERA_CONTROL, buffer); // read until registerAddress == 0
    } while (buffer[0]);
    clearStatusFlags(); // clear Command Complete flag in Status register
    if (prevFeedState) {
        feedEnabled(prevFeedState); // resume previous feed state
    }
}

void eraWriteBytes(uint16_t registerAddress, uint8_t registerValue, uint8_t repeat)
{
    // NOTE this is rarely used as it only writes 1 value to multiple registers
    bool prevFeedState = isFeedEnabled();
    if (prevFeedState) {
        feedEnabled(false); // accessing raw memory, so do this
    }
    rapWrite(PINNACLE_ERA_VALUE, registerValue);
    uint8_t buffer[2] = {(uint8_t)(registerAddress >> 8), (uint8_t)(registerAddress & 0xFF)};
    rapWriteBytes(PINNACLE_ERA_ADDR, buffer, 2);
    rapWrite(PINNACLE_ERA_CONTROL, 0x0A); // indicate writing sequential bytes
    for (uint8_t i = 0; i < repeat; i++) {
        do {
            rapRead(PINNACLE_ERA_CONTROL, buffer); // read until registerAddress == 0
        } while (buffer[0]);
        clearStatusFlags(); // clear Command Complete flag in Status register
    }
    if (prevFeedState) {
        feedEnabled(prevFeedState); // resume previous feed state
    }
}

void eraRead(uint16_t registerAddress, uint8_t* data)
{
    bool prevFeedState = isFeedEnabled();
    if (prevFeedState) {
        feedEnabled(false); // accessing raw memory, so do this
    }
    uint8_t buffer[2] = {(uint8_t)(registerAddress >> 8), (uint8_t)(registerAddress & 0xFF)};
    rapWriteBytes(PINNACLE_ERA_ADDR, buffer, 2);
    rapWrite(PINNACLE_ERA_CONTROL, 1); // indicate reading only 1 byte
    do {
        rapRead(PINNACLE_ERA_CONTROL, buffer); // read until registerAddress == 0
    } while (buffer[0]);
    rapRead(PINNACLE_ERA_VALUE, data); // get data
    clearStatusFlags();                // clear Command Complete flag in Status register
    if (prevFeedState) {
        feedEnabled(prevFeedState); // resume previous feed state
    }
}

void eraReadBytes(uint16_t registerAddress, uint8_t* data, uint8_t registerCount)
{
    bool prevFeedState = isFeedEnabled();
    if (prevFeedState) {
        feedEnabled(false); // accessing raw memory, so do this
    }
    uint8_t buffer[2] = {(uint8_t)(registerAddress >> 8), (uint8_t)(registerAddress & 0xFF)};
    rapWriteBytes(PINNACLE_ERA_ADDR, buffer, 2);
    for (uint8_t i = 0; i < registerCount; ++i) {
        rapWrite(PINNACLE_ERA_CONTROL, 5); // indicate reading sequential bytes
        do {
            rapRead(PINNACLE_ERA_CONTROL, buffer); // read until registerAddress == 0
        } while (buffer[0]);
        rapRead(PINNACLE_ERA_VALUE, data + i); // get value
        clearStatusFlags();                    // clear Command Complete flag in Status register
    }
    if (prevFeedState) {
        feedEnabled(prevFeedState); // resume previous feed state
    }
}

bool trackpad_isHardConfigured(void)
{
    if (_dataMode <= PINNACLE_ABSOLUTE) {
        uint8_t temp = 0;
        rapRead(PINNACLE_HCO_ID, &temp);
        return (temp & 0x80) > 0;
    }
    return false;
}

bool trackpad_available(void)
{
    uint8_t temp = 0;
    rapRead(PINNACLE_STATUS, &temp);
    // dprintf("trackpad_available: %02X\r\n", temp);
    return (bool)(temp & 0x0C);
}

bool trackpad_calibrate_(bool run, bool tap, bool trackError, bool nerd, bool background)
{
    if (_dataMode == PINNACLE_ABSOLUTE || _dataMode == PINNACLE_RELATIVE) {
        uint8_t temp = (tap << 4) | (trackError << 3) | (nerd << 2) | (background << 1);
        rapWrite(PINNACLE_CAL_CONFIG, temp | run);
        if (run) {
            bool done = false;
            // uint32_t timeout = millis() + 100;
            static uint16_t key_timer;
            key_timer = timer_read();

            // while (!done && millis() < timeout) { // calibration is running
            while (!done && timer_elapsed(key_timer) < 100) { // calibration is running
                done = trackpad_available();
            }
            if (done)
                clearStatusFlags(); // now that calibration is done
            return done;
        }
        return true;
    }
    return false;
}
bool trackpad_calibrate(void){
    return trackpad_calibrate_(true, true, true, true, true);
}

void trackpad_setSampleRate(uint16_t value)
{
    if (_dataMode == PINNACLE_ABSOLUTE || _dataMode == PINNACLE_RELATIVE) {
        if (value == 200 || value == 300) {
            // disable palm & noise compensations
            rapWrite(PINNACLE_FEED_CONFIG_3, 10);
            uint8_t reloadTimer = value == 300 ? 6 : 9;
            eraWriteBytes(0x019E, reloadTimer, 2);
            value = 0;
        }
        else {
            // enable palm & noise compensations
            rapWrite(PINNACLE_FEED_CONFIG_3, 0);
            eraWriteBytes(0x019E, 0x13, 2);
        }
        // bad input values interpreted as 100 by Pinnacle
        rapWrite(PINNACLE_SAMPLE_RATE, (uint8_t)value);
    }
}

void trackpad_detectFingerStylus_(bool enableFinger, bool enableStylus, uint16_t sampleRate)
{
    if (_dataMode == PINNACLE_ABSOLUTE || _dataMode == PINNACLE_RELATIVE) {
        trackpad_setSampleRate(sampleRate);
        uint8_t fingerStylus = 0;
        eraRead(0x00EB, &fingerStylus);
        fingerStylus |= (enableStylus << 2) | enableFinger;
        eraWrite(0x00EB, fingerStylus);
    }
}
void trackpad_detectFingerStylus(void ){
    trackpad_detectFingerStylus_(true, true, 100);
}

void trackpad_setAdcGain(uint8_t sensitivity)
{
    if (_dataMode <= PINNACLE_ABSOLUTE) {
        if (sensitivity >= 4)
            sensitivity = 0; // faulty input defaults to highest sensitivity
        uint8_t temp = 0;
        eraRead(0x0187, &temp);
        eraWrite(0x0187, (temp & 0x3F) | (sensitivity << 6));
    }
}

void trackpad_tuneEdgeSensitivity_(uint8_t xAxisWideZMin, uint8_t yAxisWideZMin)
{
    if (_dataMode <= PINNACLE_ABSOLUTE) {
        eraWrite(0x0149, xAxisWideZMin);
        eraWrite(0x0168, yAxisWideZMin);
    }
}
void trackpad_tuneEdgeSensitivity(void) {
    trackpad_tuneEdgeSensitivity_(4, 3);
}

bool trackpad_begin(void)
{
    wait_us(1000);
    // delay(100);
    uint8_t buffer[3] = {0}; // index 2 is relative mode defaults
    rapReadBytes(PINNACLE_FIRMWARE_ID, buffer, 2);
    if (buffer[0] == 7 || buffer[1] == 0x3A) {
        _dataMode = PINNACLE_RELATIVE;
        buffer[0] = 0; // config power (defaults) and disable anymeas flags
        buffer[1] = 0; // config absolute mode defaults and disable feed
        rapWriteBytes(PINNACLE_SYS_CONFIG, buffer, 3);
        trackpad_detectFingerStylus();          // detects both finger & stylus; sets sample rate to 100
        rapWrite(PINNACLE_Z_IDLE, 30); // 30 z-idle packets
        trackpad_setAdcGain(1);                 // most sensitive attenuation
        trackpad_tuneEdgeSensitivity();         // because "why not?" (may only be beneficial if using an overlay)
        while (trackpad_available()) {
            clearStatusFlags(); // ignore/discard all pending measurements waiting to be read()
        }
        if (trackpad_calibrate()) { // enables all compensations, runs calibration, & clearStatusFlags()
            feedEnabled(true);

            
            return true;
        }
        else {
            dprintf("Trackpad calibration failed!\r\n");
            _dataMode = PINNACLE_ERROR; // prevent further operations if calibration failed
            return false;
        }
    }
    dprintf("Trackpad initialization failed! [%02X, %02X]\r\n", buffer[0], buffer[1]);
    // else if hardware check failed
    _dataMode = PINNACLE_ERROR; // prevent further operations if hardware check failed
    return false;
}

void trackpad_setDataMode(PinnacleDataMode mode)
{
    if (mode <= PINNACLE_ABSOLUTE && _dataMode != PINNACLE_ERROR) {
        uint8_t sysConfig = 0;
        rapRead(PINNACLE_SYS_CONFIG, &sysConfig);
        sysConfig &= 0xE7; // clears AnyMeas flags
        if (mode == PINNACLE_RELATIVE || mode == PINNACLE_ABSOLUTE) {
            _dataMode = mode;
            rapWrite(PINNACLE_FEED_CONFIG_1, 1 | mode);
        }
    }
}

void trackpad_relativeModeConfig(bool taps, bool rotate90, bool secondaryTap, bool intellimouse, bool glideExtend)
{
    if (_dataMode == PINNACLE_RELATIVE) {
        uint8_t temp = (rotate90 << 7) | (!glideExtend << 4) | (!secondaryTap << 2) | (!taps << 1) | intellimouse;
        rapWrite(PINNACLE_FEED_CONFIG_2, temp);
        if (intellimouse) {
            _intellimouse = false;
            // send required cmd to enable intellimouse mode
            uint8_t sequence[6] = {0xF3, 0xC8, 0xF3, 0x64, 0xF3, 0x50};
            rapWriteCmd(sequence, 6);
            // verify cmd was accepted with the device ID cmd
            rapReadBytes(0xF2, sequence, 3);
            if (sequence[0] == 0xFA && sequence[1] == 0x03) {
                _intellimouse = true;
            }
        }
    }
}

bool is_trackpad_initialized(void) {
  if (trackpad_initialized)
    return true;
  if (!trackpad_begin()){
    // Serial.println("Trackpad initialization failed!");
    dprintln("Trackpad initialization failed!");
    return false;
  }
  trackpad_initialized = true;
  // Set the trackpad to absolute mode
  trackpad_setDataMode(PINNACLE_RELATIVE);
  trackpad_relativeModeConfig(true, false, false, false, true);  // (enable taps, rotate90)
  dprintln("Trackpad initialized successfully.");
  return true;
}


void trackpad_read(RelativeReport* report, bool readButtons)
{
    if (_dataMode == PINNACLE_RELATIVE) {
        uint8_t buffer[4] = {0};
        uint8_t skip = !readButtons;
        rapReadBytes(PINNACLE_PACKET_BYTE_0 + skip, buffer, 3 - skip + _intellimouse);
        clearStatusFlags();
        if (readButtons) {
            report->buttons &= 0xF8;
            report->buttons |= buffer[0] & 7;
        }
        report->x = (int8_t)buffer[1 - skip];
        report->y = (int8_t)buffer[2 - skip];
        if (_intellimouse)
            report->scroll = (int8_t)buffer[3 - skip];
    }
}
// void trackpad_read(RelativeReport* report)
// {
//     trackpad_read_(report, true);
// }

#endif // _CIRQUEPINNACLE_H_
