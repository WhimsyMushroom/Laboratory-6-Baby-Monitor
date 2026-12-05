// https://rainmaker.espressif.com/docs/standard-types.html

#pragma once

#include <cstring>
#include <cstdint>
#include <cstdlib>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "sdkconfig.h"

#include <esp_log.h>
#include <esp_err.h>
#include <esp_event.h>
#include <esp_rmaker_core.h>
#include <esp_rmaker_standard_types.h>
#include <esp_rmaker_standard_params.h>
#include <esp_rmaker_standard_devices.h>
#include <esp_rmaker_common_events.h>
#include <esp_rmaker_utils.h>
#include <esp_rmaker_mqtt.h>

namespace app
{
    class AppRmaker
    {
    private:
        static constexpr const char *TAG{"AppRmaker"};

        esp_rmaker_node_t *m_rmaker_node{nullptr};
        esp_rmaker_device_t *m_device{nullptr};
        esp_rmaker_param_t *m_cry_param{nullptr};

        static void event_handler(void *arg, esp_event_base_t event_base,
                                  int32_t event_id, void *event_data)
        {
            (void)arg;
            (void)event_data;

            if (event_base != RMAKER_EVENT)
            {
                return;
            }

            switch (event_id)
            {
            case RMAKER_EVENT_INIT_DONE:
                ESP_LOGI(TAG, "RainMaker core initialization completed");
                break;
            case RMAKER_EVENT_CLAIM_STARTED:
                ESP_LOGI(TAG, "RainMaker claiming started");
                break;
            case RMAKER_EVENT_CLAIM_SUCCESSFUL:
                ESP_LOGI(TAG, "RainMaker claiming successful");
                break;
            case RMAKER_EVENT_CLAIM_FAILED:
                ESP_LOGE(TAG, "RainMaker claiming failed; inspect the RainMaker claim logs above this message");
                break;
            default:
                ESP_LOGD(TAG, "RainMaker event: %ld", (long)event_id);
                break;
            }
        }

    public:
        void init()
        {
            ESP_LOGI(TAG, "Initializing RainMaker node");

            esp_rmaker_time_set_timezone(CONFIG_ESP_RMAKER_DEF_TIMEZONE);
            esp_rmaker_config_t rainmaker_cfg = {
                .enable_time_sync = true,
            };

            m_rmaker_node = esp_rmaker_node_init(&rainmaker_cfg, "Baby node", "esp.node.sensor");
            if (m_rmaker_node == nullptr)
            {
                ESP_LOGE(TAG, "esp_rmaker_node_init failed");
                ESP_ERROR_CHECK(ESP_FAIL);
            }

            m_device = esp_rmaker_device_create("Cry sensor", "esp.device.sensor", this);
            if (m_device == nullptr)
            {
                ESP_LOGE(TAG, "esp_rmaker_device_create failed");
                ESP_ERROR_CHECK(ESP_FAIL);
            }

            esp_rmaker_param_t *name_param =
                esp_rmaker_name_param_create(ESP_RMAKER_DEF_NAME_PARAM, "Cry sensor");
            if (name_param == nullptr)
            {
                ESP_LOGE(TAG, "Could not create RainMaker device name parameter");
                ESP_ERROR_CHECK(ESP_FAIL);
            }
            ESP_ERROR_CHECK(esp_rmaker_device_add_param(m_device, name_param));

            m_cry_param = esp_rmaker_param_create(
                "Baby crying", "esp.param.toggle", esp_rmaker_bool(false), PROP_FLAG_READ);
            if (m_cry_param == nullptr)
            {
                ESP_LOGE(TAG, "Could not create Baby crying parameter");
                ESP_ERROR_CHECK(ESP_FAIL);
            }

            ESP_ERROR_CHECK(esp_rmaker_param_add_ui_type(m_cry_param, ESP_RMAKER_UI_TOGGLE));
            ESP_ERROR_CHECK(esp_rmaker_device_add_param(m_device, m_cry_param));
            ESP_ERROR_CHECK(esp_rmaker_device_assign_primary_param(m_device, m_cry_param));
            ESP_ERROR_CHECK(esp_rmaker_node_add_device(m_rmaker_node, m_device));

            ESP_ERROR_CHECK(esp_event_handler_register(
                RMAKER_EVENT, ESP_EVENT_ANY_ID, &AppRmaker::event_handler, nullptr));

            ESP_LOGI(TAG, "RainMaker node, Cry sensor device, and read-only parameter created");
        }

        void start()
        {
            ESP_LOGI(TAG, "Starting RainMaker agent");
            ESP_ERROR_CHECK(esp_rmaker_start());
        }

        void update(bool state)
        {
            if (m_cry_param == nullptr)
            {
                ESP_LOGE(TAG, "Cannot report crying state: RainMaker parameter is not initialized");
                return;
            }

            const esp_err_t update_err =
                esp_rmaker_param_update_and_report(m_cry_param, esp_rmaker_bool(state));
            if (update_err != ESP_OK)
            {
                ESP_LOGE(TAG, "Failed to report crying state: %s", esp_err_to_name(update_err));
                return;
            }

            if (state)
            {
                const esp_err_t alert_err = esp_rmaker_raise_alert("crying");
                if (alert_err != ESP_OK)
                {
                    ESP_LOGE(TAG, "Failed to queue RainMaker crying alert: %s", esp_err_to_name(alert_err));
                }
            }
        }
    };
}
