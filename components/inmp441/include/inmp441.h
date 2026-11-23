#pragma once

#include <stddef.h>
#include <stdint.h>
#include "esp_err.h"
#include "freertos/FreeRTOS.h"

#ifdef __cplusplus
extern "C" {
#endif

esp_err_t inmp441_init(void);

/** Read signed mono PCM samples from the INMP441 left I2S channel. */
esp_err_t inmp441_read(int16_t *samples, size_t sample_capacity,
                       size_t *samples_read, TickType_t timeout_ticks);

#ifdef __cplusplus
}
#endif
