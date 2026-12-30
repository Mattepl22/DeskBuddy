#ifndef DISPLAY_H
#define DISPLAY_H

#include <stdint.h>

#include "driver/gpio.h"
#include "driver/spi_common.h"
#include "driver/spi_master.h"
#include "esp_err.h"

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
    display_config_t config;
} display_t;

/********************************************************************
 *                     INIT FUNCTIONS
 ********************************************************************/
esp_err_t display_init(display_t *d, spi_host_device_t host_id, spi_device_handle_t handle);

/********************************************************************
 *                     DISPLAY FUNCTIONS
 ********************************************************************/
esp_err_t display_draw(display_t *d);

#endif