/* Seeed XIAO ESP32-S3 pin assignment — see Documents/hardware-design.md */
#pragma once

#include "driver/gpio.h"

#define PIN_SPI_SCK   GPIO_NUM_7   /* D8  */
#define PIN_SPI_MISO  GPIO_NUM_8   /* D9  */
#define PIN_SPI_MOSI  GPIO_NUM_9   /* D10 */

#define PIN_CS_IMU1   GPIO_NUM_1   /* D0  */
#define PIN_CS_IMU2   GPIO_NUM_2   /* D1  */

/* D2 = GPIO3 is an ESP32-S3 strapping pin (JTAG source select). It is ignored with the
   default eFuses; never burn EFUSE_STRAP_JTAG_SEL. Revisit for the v2 PCB. */
#define PIN_CS_SD     GPIO_NUM_3   /* D2  */

#define PIN_INT_IMU1  GPIO_NUM_4   /* D3  */
#define PIN_INT_IMU2  GPIO_NUM_5   /* D4  */
#define PIN_BUTTON    GPIO_NUM_6   /* D5  */
