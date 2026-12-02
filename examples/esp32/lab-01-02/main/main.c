#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#define LED GPIO_NUM_25
#define BTN GPIO_NUM_27
void app_main(void){
    gpio_config_t out={.pin_bit_mask=1ULL<<LED,.mode=GPIO_MODE_OUTPUT};
    gpio_config_t in={.pin_bit_mask=1ULL<<BTN,.mode=GPIO_MODE_INPUT,
                      .pull_up_en=GPIO_PULLUP_ENABLE};
    ESP_ERROR_CHECK(gpio_config(&out));
    ESP_ERROR_CHECK(gpio_config(&in));
    int last=1, stable=1, count=0, led=0;
    for(;;){
        int now=gpio_get_level(BTN);
        count=(now==last)?count+1:1;
        last=now;
        if(count>=3){
            count=3;
            if(now!=stable){
                stable=now;
                if(!stable) gpio_set_level(LED,led=!led);
            }
        }
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}
