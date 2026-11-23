#pragma once

#include <array>
#include <cstdint>
#include <mutex>
#include <functional>
#include "esp_log.h"
#include "esp_err.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "inmp441.h"
#include "edge-impulse-sdk/classifier/ei_run_classifier.h"

namespace app
{
    class AppAudio
    {
    private:
        static constexpr const char *TAG{"app-audio"};
        static constexpr int CRYING_IDX{0};
        static constexpr int NOISE_IDX{1};
        static constexpr float CLASSIFICATION_THRESHOLD{0.8f};
        static constexpr int AUDIO_BUFFER_SIZE{16000};
        static constexpr size_t I2S_BLOCK_SIZE{256};

        // The WROOM-32 has no PSRAM, so keep the rolling and inference windows
        // as compact 16-bit PCM samples in static RAM.
        std::array<int16_t, AUDIO_BUFFER_SIZE> m_audio_buffer{};
        std::array<int16_t, AUDIO_BUFFER_SIZE> m_features{};
        int m_audio_buffer_ptr{0};
        int m_audio_samples_collected{0};
        std::mutex m_features_mutex;

        std::function<void(bool)> m_crying_fn;
        bool m_crying{false};

        static void feedTask(void *arg);
        static void actionTask(void *arg);

    public:
        void init(std::function<void(bool)> f)
        {
            m_crying_fn = f;
            m_crying = false;
            ESP_ERROR_CHECK(inmp441_init());
        }

        void start(void)
        {
            if (xTaskCreatePinnedToCore(feedTask, "mic-feed", 6144, this, 5, nullptr, 1) != pdPASS)
            {
                ESP_LOGE(TAG, "Could not create microphone task");
                return;
            }

            if (xTaskCreatePinnedToCore(actionTask, "cry-detect", 8192, this, 4, nullptr, 1) != pdPASS)
            {
                ESP_LOGE(TAG, "Could not create cry detection task");
            }
        }
    };

    void AppAudio::feedTask(void *arg)
    {
        AppAudio *obj{static_cast<AppAudio *>(arg)};
        int16_t samples[I2S_BLOCK_SIZE];

        while (true)
        {
            size_t samples_read{0};
            const esp_err_t err = inmp441_read(samples, I2S_BLOCK_SIZE, &samples_read, portMAX_DELAY);
            if (err != ESP_OK)
            {
                ESP_LOGE(TAG, "I2S microphone read failed: %s", esp_err_to_name(err));
                vTaskDelay(pdMS_TO_TICKS(100));
                continue;
            }

            {
                std::lock_guard<std::mutex> guard(obj->m_features_mutex);
                for (size_t i = 0; i < samples_read; ++i)
                {
                    obj->m_audio_buffer_ptr %= AUDIO_BUFFER_SIZE;
                    obj->m_audio_buffer[obj->m_audio_buffer_ptr++] = samples[i];
                }

                obj->m_audio_samples_collected += static_cast<int>(samples_read);
                if (obj->m_audio_samples_collected > AUDIO_BUFFER_SIZE)
                {
                    obj->m_audio_samples_collected = AUDIO_BUFFER_SIZE;
                }
            }
        }
    }

    void AppAudio::actionTask(void *arg)
    {
        AppAudio *obj{static_cast<AppAudio *>(arg)};
        ei_impulse_result_t result{};

        auto get_data_fn = [obj](size_t offset, size_t length, float *out_ptr) -> int
        {
            for (size_t i = 0; i < length; ++i)
            {
                out_ptr[i] = static_cast<float>(obj->m_features[offset + i]);
            }
            return 0;
        };

        while (true)
        {
            bool window_ready{false};
            {
                std::lock_guard<std::mutex> guard(obj->m_features_mutex);
                window_ready = (obj->m_audio_samples_collected == AUDIO_BUFFER_SIZE);
                if (window_ready)
                {
                    // The write pointer points at the oldest sample once the ring is full.
                    for (int i = 0; i < AUDIO_BUFFER_SIZE; ++i)
                    {
                        obj->m_features[i] = obj->m_audio_buffer[(obj->m_audio_buffer_ptr + i) % AUDIO_BUFFER_SIZE];
                    }
                }
            }

            if (window_ready)
            {
                signal_t features_signal{get_data_fn, AUDIO_BUFFER_SIZE};
                if (run_classifier(&features_signal, &result) == EI_IMPULSE_OK)
                {
                    const float crying_score = result.classification[CRYING_IDX].value;
                    const float noise_score = result.classification[NOISE_IDX].value;

                    // Follow the model's 0.8 threshold and retain the previous state
                    // when neither class is confident enough.
                    if (crying_score >= CLASSIFICATION_THRESHOLD && crying_score > noise_score && !obj->m_crying)
                    {
                        obj->m_crying_fn(true);
                        obj->m_crying = true;
                    }
                    else if (noise_score >= CLASSIFICATION_THRESHOLD && noise_score > crying_score && obj->m_crying)
                    {
                        obj->m_crying_fn(false);
                        obj->m_crying = false;
                    }
                }
                else
                {
                    ESP_LOGW(TAG, "Edge Impulse inference failed");
                }
            }

            vTaskDelay(pdMS_TO_TICKS(1000));
        }
    }
}
