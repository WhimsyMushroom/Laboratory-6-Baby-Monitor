#include "inmp441.h"

#include <stdbool.h>
#include "driver/i2s.h"
#include "esp_intr_alloc.h"
#include "esp_log.h"
#include "sdkconfig.h"

#define INMP441_I2S_PORT I2S_NUM_0
#define INMP441_SAMPLE_RATE 16000
#define INMP441_MAX_READ_SAMPLES 256

static const char *TAG = "inmp441";
static bool s_initialized;

esp_err_t inmp441_init(void)
{
    if (s_initialized) {
        return ESP_OK;
    }

    const i2s_config_t i2s_config = {
        .mode = I2S_MODE_MASTER | I2S_MODE_RX,
        .sample_rate = INMP441_SAMPLE_RATE,
        .bits_per_sample = I2S_BITS_PER_SAMPLE_32BIT,
        .channel_format = I2S_CHANNEL_FMT_ONLY_LEFT,
        .communication_format = I2S_COMM_FORMAT_STAND_I2S,
        .intr_alloc_flags = ESP_INTR_FLAG_LEVEL1,
        .dma_buf_count = 8,
        .dma_buf_len = INMP441_MAX_READ_SAMPLES,
        .use_apll = false,
        .tx_desc_auto_clear = false,
        .fixed_mclk = 0,
    };

    const esp_err_t install_err = i2s_driver_install(INMP441_I2S_PORT, &i2s_config, 0, NULL);
    if (install_err != ESP_OK) {
        ESP_LOGE(TAG, "I2S driver install failed: %s", esp_err_to_name(install_err));
        return install_err;
    }

    const i2s_pin_config_t pin_config = {
        .mck_io_num = I2S_PIN_NO_CHANGE,
        .bck_io_num = CONFIG_INMP441_BCLK_GPIO,
        .ws_io_num = CONFIG_INMP441_WS_GPIO,
        .data_out_num = I2S_PIN_NO_CHANGE,
        .data_in_num = CONFIG_INMP441_DATA_GPIO,
    };

    const esp_err_t pin_err = i2s_set_pin(INMP441_I2S_PORT, &pin_config);
    if (pin_err != ESP_OK) {
        ESP_LOGE(TAG, "I2S pin setup failed: %s", esp_err_to_name(pin_err));
        i2s_driver_uninstall(INMP441_I2S_PORT);
        return pin_err;
    }

    s_initialized = true;
    ESP_LOGI(TAG, "INMP441 ready: 16 kHz, left channel, BCLK=%d WS=%d SD=%d",
             CONFIG_INMP441_BCLK_GPIO, CONFIG_INMP441_WS_GPIO, CONFIG_INMP441_DATA_GPIO);
    return ESP_OK;
}

esp_err_t inmp441_read(int16_t *samples, size_t sample_capacity,
                       size_t *samples_read, TickType_t timeout_ticks)
{
    if (samples == NULL || samples_read == NULL || sample_capacity == 0 ||
        sample_capacity > INMP441_MAX_READ_SAMPLES) {
        return ESP_ERR_INVALID_ARG;
    }
    if (!s_initialized) {
        return ESP_ERR_INVALID_STATE;
    }

    *samples_read = 0;
    int32_t raw_samples[INMP441_MAX_READ_SAMPLES];
    size_t bytes_read = 0;
    const esp_err_t err = i2s_read(INMP441_I2S_PORT, raw_samples,
                                   sample_capacity * sizeof(raw_samples[0]),
                                   &bytes_read, timeout_ticks);
    if (err != ESP_OK) {
        return err;
    }
    if (bytes_read % sizeof(raw_samples[0]) != 0) {
        return ESP_ERR_INVALID_SIZE;
    }

    *samples_read = bytes_read / sizeof(raw_samples[0]);
    for (size_t i = 0; i < *samples_read; ++i) {
        // The INMP441 sends 24-bit I2S data in a 32-bit slot. Keep the most
        // significant 16 bits for the Edge Impulse 16-bit PCM input window.
        samples[i] = (int16_t)(raw_samples[i] >> 16);
    }

    return (*samples_read > 0) ? ESP_OK : ESP_ERR_TIMEOUT;
}
