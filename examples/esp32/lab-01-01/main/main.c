#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#define LED GPIO_NUM_25
void app_main(void){
    gpio_config_t cfg={.pin_bit_mask=1ULL<<LED,.mode=GPIO_MODE_OUTPUT};
    ESP_ERROR_CHECK(gpio_config(&cfg));
    int level=0;
    for(;;){
        level=!level;
        ESP_ERROR_CHECK(gpio_set_level(LED,level));
        ESP_LOGI("BLINK","LED=%d",level);
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}
