#pragma once

#include <esp_log.h>
#include <esp_err.h>
#include <nvs_flash.h>
#include <app_wifi.h>

namespace app
{
    class AppDriver
    {
    private:
        static constexpr const char *TAG{"AppDriver"};

    public:
        void init()
        {
            ESP_LOGI(TAG, "Initializing default NVS partition");

            esp_err_t err = nvs_flash_init();
            if (err == ESP_ERR_NVS_NO_FREE_PAGES ||
                err == ESP_ERR_NVS_NEW_VERSION_FOUND)
            {
                // This only erases the default "nvs" partition. The separate
                // RainMaker factory partition ("fctry") is not erased here.
                // Wi-Fi provisioning credentials will need to be entered again.
                ESP_LOGW(TAG, "NVS needs recovery (0x%x); erasing default NVS partition", (unsigned int)err);
                ESP_ERROR_CHECK(nvs_flash_erase());
                err = nvs_flash_init();
            }
            ESP_ERROR_CHECK(err);

            ESP_LOGI(TAG, "Initializing Wi-Fi provisioning");
            app_wifi_init();
        }

        void start()
        {
            ESP_LOGI(TAG, "Starting Wi-Fi provisioning with MAC-based PoP");
            // MAC-based PoP does not depend on pre-generated random bytes in
            // the factory NVS partition. This is suitable for a development
            // board that has not been provisioned at manufacturing time.
            const esp_err_t err = app_wifi_start(POP_TYPE_MAC);
            if (err != ESP_OK)
            {
                ESP_LOGE(TAG, "Wi-Fi provisioning failed to start: %s (0x%x)",
                         esp_err_to_name(err), (unsigned int)err);
                ESP_ERROR_CHECK(err);
            }
        }
    };
}
