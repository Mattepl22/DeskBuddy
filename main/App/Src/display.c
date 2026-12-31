#include "display.h"

#include "string.h"

#define SPI_WRITE_SPEED_HZ 10000000 // 10^9/66ns = 15151515Hz
#define SPI_READ_SPEED_HZ 1000000   // 10^9/150ns = 6666666Hz

#define DISPLAY_COMMAND_TRANSMIT 0
#define DISPLAY_DATA_TRANSMIT 1

/**********************************************************************************
 * @fn              - display_init
 *
 * @brief           - Initialization of the display
 *
 * @param[*d]       - Pointer to the display struct
 * @param[host_id]  - ID of the spi host
 *
 * @return          - ESP_OK if the initialization ends well
 *
 * @note            - none
 **********************************************************************************/
esp_err_t display_init(display_t *d, spi_host_device_t host_id)
{
    esp_err_t ret_value;

    if (host_id == SPI1_HOST)
        return ESP_ERR_INVALID_ARG;

    d->config.host_id = host_id;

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
    ret_value = spi_bus_initialize(d->config.host_id, &bus_config, SPI_DMA_CH_AUTO);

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

    if (ret_value != ESP_OK)
        return ret_value;

    memset(d->data.cmd_buffer, 0, sizeof(d->data.cmd_buffer));
    memset(d->data.rx_buffer, 0, sizeof(d->data.rx_buffer));
    memset(d->data.tx_buffer, 0, sizeof(d->data.tx_buffer));
    memset(&d->data.transaction, 0, sizeof(d->data.transaction));

    return ESP_OK;
}

/**********************************************************************************
 * @fn              - display_write
 *
 * @brief           - SPI transmission sequence
 *
 * @param[*d]       - Pointer to the display struct
 * @param[*command] - Display command to send
 * @param[*data]    - Display data to send
 *
 * @return          - ESP_OK if the initialization ends well
 *
 * @note            - none
 **********************************************************************************/
esp_err_t display_write(display_t *d, const char *command, const char *data)
{
    esp_err_t ret;

    // Copio comando e dato nell'array dedicato
    snprintf(d->data.cmd_buffer, sizeof(d->data.cmd_buffer), command);
    snprintf(d->data.tx_buffer, sizeof(d->data.tx_buffer), data);

    // Devo mandare il comando e poi il dato

    // Preparazione della struttura "transaction" per inviare il comando
    d->data.transaction.length = sizeof(d->data.cmd_buffer) * 8; // Numero di bit
    d->data.transaction.tx_buffer = command;

    // Ora posso inviare il comando
    gpio_set_level(d->config.pin.a0, DISPLAY_COMMAND_TRANSMIT);
    ret = spi_device_transmit(d->config.handle, &d->data.transaction);

    if (ret != ESP_OK)
        return ret;

    // Preparazione della struttura "transaction" per inviare il dato
    d->data.transaction.length = sizeof(d->data.tx_buffer) * 8; // Numero di bit
    d->data.transaction.tx_buffer = data;

    gpio_set_level(d->config.pin.a0, DISPLAY_DATA_TRANSMIT);
    ret = spi_device_transmit(d->config.handle, &d->data.transaction);

    return ret;
}