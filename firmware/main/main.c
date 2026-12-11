/* HockeyStick v1 — boot smoke test: SPI bus, two LSM6DSV320X, microSD boot counter. */

#include <stdio.h>

#include "esp_log.h"
#include "esp_vfs_fat.h"
#include "driver/spi_master.h"
#include "sdmmc_cmd.h"

#include "board.h"

static const char *TAG = "boot";

#define SPI_CLOCK_HZ           (1000 * 1000)  /* 1 MHz, long shaft cable */
#define IMU_REG_WHO_AM_I       0x0F
#define IMU_WHO_AM_I_EXPECTED  0x73           /* LSM6DSV320X datasheet DS14623 Rev 3, 9.13 */
#define SD_MOUNT_POINT         "/sdcard"
#define BOOT_FILE              SD_MOUNT_POINT "/boot.txt"

/* One 16-clock read: 0x80 | address, then one dummy byte for the data. */
static esp_err_t imu_read_who_am_i(spi_device_handle_t dev, uint8_t *out)
{
    const uint8_t tx[2] = { IMU_REG_WHO_AM_I | 0x80, 0x00 };
    uint8_t rx[2] = { 0 };
    spi_transaction_t t = {
        .length = 16,
        .tx_buffer = tx,
        .rx_buffer = rx,
    };

    esp_err_t err = spi_device_transmit(dev, &t);
    if (err == ESP_OK) {
        *out = rx[1];
    }
    return err;
}

static void imu_check(int index, gpio_num_t cs_pin)
{
    spi_device_interface_config_t dev_cfg = {
        .mode = 3,              /* LSM6DSV320X: SPC idles high, data on the falling edge */
        .clock_speed_hz = SPI_CLOCK_HZ,
        .spics_io_num = cs_pin,
        .queue_size = 1,
    };
    spi_device_handle_t dev = NULL;
    esp_err_t err = spi_bus_add_device(SPI2_HOST, &dev_cfg, &dev);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "IMU %d: FAIL, cannot add SPI device (%s)", index, esp_err_to_name(err));
        return;
    }

    uint8_t who_am_i = 0;
    err = imu_read_who_am_i(dev, &who_am_i);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "IMU %d: FAIL, SPI read error (%s)", index, esp_err_to_name(err));
    } else if (who_am_i != IMU_WHO_AM_I_EXPECTED) {
        ESP_LOGE(TAG, "IMU %d: FAIL, WHO_AM_I 0x%02X (expected 0x%02X)",
                 index, who_am_i, IMU_WHO_AM_I_EXPECTED);
    } else {
        ESP_LOGI(TAG, "IMU %d: OK, WHO_AM_I 0x%02X", index, who_am_i);
    }
}

static void sd_write_boot_count(void)
{
    sdmmc_host_t host = SDSPI_HOST_DEFAULT();
    host.slot = SPI2_HOST;
    sdspi_device_config_t slot_cfg = SDSPI_DEVICE_CONFIG_DEFAULT();
    slot_cfg.host_id = SPI2_HOST;
    slot_cfg.gpio_cs = PIN_CS_SD;

    esp_vfs_fat_mount_config_t mount_cfg = {
        .format_if_mount_failed = false,
        .max_files = 4,
        .allocation_unit_size = 16 * 1024,
    };
    sdmmc_card_t *card = NULL;

    esp_err_t err = esp_vfs_fat_sdspi_mount(SD_MOUNT_POINT, &host, &slot_cfg, &mount_cfg, &card);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "SD: FAIL, mount (%s)", esp_err_to_name(err));
        return;
    }

    unsigned int boots = 0;
    FILE *f = fopen(BOOT_FILE, "r");
    if (f != NULL) {
        if (fscanf(f, "%u", &boots) != 1) {
            boots = 0;
        }
        fclose(f);
    }

    boots++;
    f = fopen(BOOT_FILE, "w");
    if (f == NULL) {
        ESP_LOGE(TAG, "SD: FAIL, cannot open %s for writing", BOOT_FILE);
        return;
    }
    fprintf(f, "%u\n", boots);
    fclose(f);

    ESP_LOGI(TAG, "SD: OK, %s = %u", BOOT_FILE, boots);
}

void app_main(void)
{
    spi_bus_config_t bus_cfg = {
        .mosi_io_num = PIN_SPI_MOSI,
        .miso_io_num = PIN_SPI_MISO,
        .sclk_io_num = PIN_SPI_SCK,
        .quadwp_io_num = -1,
        .quadhd_io_num = -1,
        .max_transfer_sz = 4000,
    };

    esp_err_t err = spi_bus_initialize(SPI2_HOST, &bus_cfg, SPI_DMA_CH_AUTO);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "SPI bus: FAIL (%s)", esp_err_to_name(err));
        return;
    }
    ESP_LOGI(TAG, "SPI bus: OK");

    imu_check(1, PIN_CS_IMU1);
    imu_check(2, PIN_CS_IMU2);

    sd_write_boot_count();
}
