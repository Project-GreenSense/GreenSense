#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "dht.h"
#include "esp_log.h"

static const char *TAG = "DHT11";

#define SENSOR_PIN GPIO_NUM_4

void dht11(void *par)
{
    float temperature, humidity;

    while (1) {
        esp_err_t err = dht_read_float_data(DHT_TYPE_DHT11, SENSOR_PIN, &humidity, &temperature);
        if (err == ESP_OK) {
            ESP_LOGI(TAG, "Humidity: %.1f%%, temperature: %.1f C", humidity, temperature);
        } else {
            ESP_LOGE(TAG, "Could not read the sensor: %s", esp_err_to_name(err));
        }
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}

void app_main(void)
{
    xTaskCreate(dht11, "dht11", 4096, NULL, 5, NULL);
}
