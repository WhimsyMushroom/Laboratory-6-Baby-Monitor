#pragma once

#include <esp_log.h>
#include <esp_err.h>
#include <nvs_flash.h>
#include <app_wifi.h>

namespace app
{
    class AppDriver
    {
    public:
        void init()
        {
            ESP_LOGI("AppDriver", "Initializing NVS");

            // Never automatically erase persistent NVS data.
            ESP_ERROR_CHECK(nvs_flash_init());

            ESP_LOGI("AppDriver", "Initializing Wi-Fi");
            app_wifi_init();
        }

        void start()
        {
            app_wifi_start(POP_TYPE_RANDOM);
        }
    };
}