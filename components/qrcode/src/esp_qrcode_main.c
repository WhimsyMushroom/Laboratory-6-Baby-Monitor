// Copyright 2020 Espressif Systems (Shanghai) PTE LTD
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

#include <stdio.h>
#include <esp_err.h>
#include "esp_log.h"
#include <esp_rmaker_utils.h>
#include "qrcodegen.h"
#include "qrcode.h"

static const char *TAG = "qrcode";

void esp_qrcode_print_console(esp_qrcode_handle_t qrcode)
{
    int size = qrcodegen_getSize(qrcode);
    int border = 4;

    for (int y = -border; y < size + border; y++) {
        for (int x = -border; x < size + border; x++) {
            int dark = qrcodegen_getModule(qrcode, x, y) ? 1 : 0;
            putchar(dark ? '#' : ' ');
            putchar(dark ? '#' : ' ');
        }
        putchar('\n');
    }
    putchar('\n');
    fflush(stdout);
}

esp_err_t esp_qrcode_generate(esp_qrcode_config_t *cfg, const char *text)
{
    enum qrcodegen_Ecc ecc_lvl;
    uint8_t *qrcode, *tempbuf;
    esp_err_t err = ESP_FAIL;

    qrcode = MEM_CALLOC_EXTRAM(1, qrcodegen_BUFFER_LEN_FOR_VERSION(cfg->max_qrcode_version));
    if (!qrcode) {
        return ESP_ERR_NO_MEM;
    }

    tempbuf = MEM_CALLOC_EXTRAM(1, qrcodegen_BUFFER_LEN_FOR_VERSION(cfg->max_qrcode_version));
    if (!tempbuf) {
        free(qrcode);
        return ESP_ERR_NO_MEM;
    }

    switch(cfg->qrcode_ecc_level) {
        case ESP_QRCODE_ECC_LOW:
            ecc_lvl = qrcodegen_Ecc_LOW;
            break;
        case ESP_QRCODE_ECC_MED:
            ecc_lvl = qrcodegen_Ecc_MEDIUM;
            break;
        case ESP_QRCODE_ECC_QUART:
            ecc_lvl = qrcodegen_Ecc_QUARTILE;
            break;
        case ESP_QRCODE_ECC_HIGH:
            ecc_lvl = qrcodegen_Ecc_HIGH;
            break;
        default:
            ecc_lvl = qrcodegen_Ecc_LOW;
            break;
    }

    ESP_LOGD(TAG, "Encoding below text with ECC LVL %d & QR Code Version %d",
             ecc_lvl, cfg->max_qrcode_version);
    ESP_LOGD(TAG, "%s", text);
    // Make and print the QR Code symbol
    bool ok = qrcodegen_encodeText(text, tempbuf, qrcode, ecc_lvl,
                                   qrcodegen_VERSION_MIN, cfg->max_qrcode_version,
                                   qrcodegen_Mask_AUTO, true);
    if (ok && cfg->display_func) {
        cfg->display_func((esp_qrcode_handle_t)qrcode);
        err = ESP_OK;
    }

    free(qrcode);
    free(tempbuf);
    return err;
}

esp_err_t qrcode_display(const char *text)
{
#define MAX_QRCODE_VERSION 5
    esp_qrcode_config_t cfg = ESP_QRCODE_CONFIG_DEFAULT();
    cfg.max_qrcode_version = MAX_QRCODE_VERSION;
    return esp_qrcode_generate(&cfg, text);
}
