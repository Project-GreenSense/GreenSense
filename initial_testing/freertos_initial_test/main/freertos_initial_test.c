#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include "driver/gpio.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static const char *TAG = "blink-led";

typedef struct {
    gpio_num_t pin;
    uint32_t delay_ms;
} led_config_t;

void blink_led(void *pvParameter)
{
    led_config_t *config = (led_config_t *)pvParameter;
    const gpio_num_t GPIO_NUM = config->pin;
    const uint32_t DELAY_MS = config->delay_ms;
    bool led_state = false;
    gpio_reset_pin(GPIO_NUM);
    gpio_set_direction(GPIO_NUM, GPIO_MODE_OUTPUT);

    while (1) {
        ESP_LOGI(TAG, "Turning LED at pin %d %s", GPIO_NUM, led_state == true ? "ON" : "OFF");
        gpio_set_level(GPIO_NUM, led_state);
        led_state = !led_state;
        vTaskDelay(DELAY_MS / portTICK_PERIOD_MS);
    }
}

void app_main(void)
{
    static led_config_t LED1 = { .pin = GPIO_NUM_13, .delay_ms = 400};
    static led_config_t LED2 = { .pin = GPIO_NUM_14, .delay_ms = 400};
    static led_config_t LED3 = { .pin = GPIO_NUM_27, .delay_ms = 400};

    ESP_LOGI(TAG, "Starting FreeRTOS task...");

    xTaskCreate(
        blink_led,
        "Blink 1st LED",
        4096,
        &LED1,
        1,
        NULL
    );

    xTaskCreate(
        blink_led,
        "Blink 2nd LED",
        4096, 
        &LED2,
        2, 
        NULL
    );

    xTaskCreate(
        blink_led,
        "Blink 3rd LED",
        4096, 
        &LED3,
        3,
        NULL
    );
}
