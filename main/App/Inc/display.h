#ifndef DISPLAY_H
#define DISPLAY_H

#include <stdint.h>

#include "driver/gpio.h"
#include "driver/spi_common.h"
#include "driver/spi_master.h"
#include "esp_err.h"

#define MAX_BYTE_DATA 128

typedef struct
{
    gpio_num_t led;
    gpio_num_t sck;
    gpio_num_t sda;
    gpio_num_t a0;
    gpio_num_t reset;
    gpio_num_t cs;
} display_pin_t;

typedef struct
{
    display_pin_t pin;
    spi_host_device_t host_id;
    spi_device_handle_t handle;
} display_config_t;

typedef struct
{
    char cmd_buffer[MAX_BYTE_DATA];
    char tx_buffer[MAX_BYTE_DATA];
    char rx_buffer[MAX_BYTE_DATA];
    spi_transaction_t transaction;
} display_data_t;

typedef struct
{
    display_config_t config;
    display_data_t data;
} display_t;

/********************************************************************
 *                     INIT FUNCTIONS
 ********************************************************************/
esp_err_t display_init(display_t *d, spi_host_device_t host_id);

/********************************************************************
 *                     DISPLAY FUNCTIONS
 ********************************************************************/
esp_err_t display_write(display_t *d, const char *command, const char *data);

#endif