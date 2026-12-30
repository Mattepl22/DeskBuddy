#include "display.h"

#define SPI_WRITE_SPEED_HZ 10000000 // 10^9/66ns = 15151515Hz
#define SPI_READ_SPEED_HZ 1000000   // 10^9/150ns = 6666666Hz

/**********************************************************************************
 * @fn              - display_init
 *
 * @brief           - Initialization of the display
 *
 * @param[*d]       - Pointer to the display struct
 *
 * @return          - Initialization status
 *
 * @note            - none
 **********************************************************************************/
esp_err_t display_init(display_t *d, spi_host_device_t host_id, spi_device_handle_t handle)
{
    esp_err_t ret_value;

    if (host_id == SPI1_HOST)
        return ESP_ERR_INVALID_ARG;

    d->config.host_id = host_id;
    d->config.handle = handle;

    // Configuro i pin come output. Solo questi perchè gli altri li comanda
    // la libreria SPI
    gpio_config_t pin_config = {
        .pin_bit_mask = (1ULL << d->config.pin.led) | (1ULL << d->config.pin.a0) |
                        (1ULL << d->config.pin.cs),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE};

    ret_value = gpio_config(&pin_config);

    if (ret_value != ESP_OK)
        return ret_value;

    // Configurazione SPI bus
    spi_bus_config_t bus_config = {
        .mosi_io_num = d->config.pin.sda,
        .miso_io_num = -1,
        .sclk_io_num = d->config.pin.sck

    };

    // SPI2_HOST perchè, da documentazione, SPI1 non è supportata
    ret_value = spi_bus_initialize(d->config.host_id, &bus_config, SPI_DMA_DISABLED);

    // Aggiunta del dispositivo SPI
    spi_device_interface_config_t dev_interface = {
        .mode = 0,
        .clock_speed_hz = SPI_WRITE_SPEED_HZ,
        .duty_cycle_pos = 128,
        .spics_io_num = d->config.pin.cs,
        .queue_size = 1};

    if (ret_value != ESP_OK)
        return ret_value;

    ret_value = spi_bus_add_device(d->config.host_id, &dev_interface, &d->config.handle);

    return ret_value;
}

esp_err_t display_draw(display_t *d)
{

    return ESP_OK;
}