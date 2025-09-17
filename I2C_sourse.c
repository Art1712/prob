/*
 * I2C_sourse.c
 *
 *  Created on: 10 февр. 2025 г.
 *      Author: root
 */

#include "HEADER.h"
//#include "driver/i2c_master.h"

#define ADS_addr 0b01001000


//================================================================================================
#define I2C_PORT_NUM_0		-1
#define I2C_MASTER_SCL_IO	22
#define I2C_MASTER_SDA_IO	21
#define I2C_ADDR_BIT_LEN_7	7
//================================================================================================

// Переменные I2C 
	i2c_master_bus_handle_t bus_handle;
	i2c_master_dev_handle_t dev_handle;

void I2C_init(void)
{
	// Настраиваем I2C
	//======================================================================================================
	i2c_master_bus_config_t i2c_mst_config = {
	.clk_source = I2C_CLK_SRC_DEFAULT,
	.i2c_port = I2C_PORT_NUM_0,
    .scl_io_num = I2C_MASTER_SCL_IO,
    .sda_io_num = I2C_MASTER_SDA_IO,
    .glitch_ignore_cnt = 7,
    .flags.enable_internal_pullup = true,
	};
	//i2c_master_bus_handle_t bus_handle;
	ESP_ERROR_CHECK(i2c_new_master_bus(&i2c_mst_config, &bus_handle));
	
	i2c_device_config_t dev_cfg = {
    .dev_addr_length = I2C_ADDR_BIT_LEN_7,
    .device_address = ADS_addr,
    .scl_speed_hz = 100000,
	};
	//i2c_master_dev_handle_t dev_handle;
	ESP_ERROR_CHECK(i2c_master_bus_add_device(bus_handle, &dev_cfg, &dev_handle));
	//======================================================================================================
}

void I2C_write(const uint8_t *p, const uint8_t write_size)
{
	ESP_ERROR_CHECK(i2c_master_transmit(dev_handle, p, write_size, -1));
	vTaskDelay(1 / portTICK_PERIOD_MS);
}

void I2C_read(uint8_t *p, uint8_t read_size)
{
	ESP_ERROR_CHECK(i2c_master_receive(dev_handle, p, read_size, -1));
	vTaskDelay(1 / portTICK_PERIOD_MS);
}
