#include <stdio.h>
#include "esp_log.h"
#include "driver/i2c_master.h"
#include "mlx90614.h"

#define I2C_SDA_GPIO  21
#define I2C_SCL_GPIO  22
#define NEW_ADDR      0x5B   /* Change this to desired 7-bit address */

static const char *TAG = "addr_prog";

void app_main(void)
{
    i2c_master_bus_config_t bus_cfg = {
        .i2c_port = I2C_NUM_0,
        .sda_io_num = I2C_SDA_GPIO,
        .scl_io_num = I2C_SCL_GPIO,
        .clk_source = I2C_CLK_SRC_DEFAULT,
        .glitch_ignore_cnt = 7,
        .flags.enable_internal_pullup = true,
    };
    i2c_master_bus_handle_t bus;
    ESP_ERROR_CHECK(i2c_new_master_bus(&bus_cfg, &bus));

    ESP_LOGI(TAG, "Reprogramming sensor SMBus address to 0x%02X ...", NEW_ADDR);
    ESP_ERROR_CHECK(mlx90614_set_smbus_address(bus, NEW_ADDR));
    ESP_LOGI(TAG, "Done. Power-cycle the sensor now.");
}
