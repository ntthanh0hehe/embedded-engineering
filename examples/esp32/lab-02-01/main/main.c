#include <stdint.h>
#include <stdlib.h>
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "esp_timer.h"
#include "esp_log.h"
#define BTN GPIO_NUM_27
static QueueHandle_t q;
static void button_isr(void *arg){
    (void)arg;
    int64_t t=esp_timer_get_time();
    BaseType_t woken=pdFALSE;
    // Queue đầy: bỏ sự kiện mới trong demo.
    xQueueSendFromISR(q,&t,&woken);
    if(woken) portYIELD_FROM_ISR();
}
static void consumer(void *arg){
    (void)arg;
    int64_t t,last=-150000;
    for(;;){
        if(xQueueReceive(q,&t,portMAX_DELAY)==pdTRUE &&
           t-last>=150000){
            last=t;
            ESP_LOGI("BTN","Accepted edge");
        }
    }
}
void app_main(void){
    q=xQueueCreate(16,sizeof(int64_t));
    if(!q) abort();
    gpio_config_t cfg={.pin_bit_mask=1ULL<<BTN,.mode=GPIO_MODE_INPUT,
        .pull_up_en=GPIO_PULLUP_ENABLE,.intr_type=GPIO_INTR_NEGEDGE};
    ESP_ERROR_CHECK(gpio_config(&cfg));
    if(xTaskCreate(consumer,"button",3072,NULL,5,NULL)!=pdPASS) abort();
    ESP_ERROR_CHECK(gpio_install_isr_service(0));
    ESP_ERROR_CHECK(gpio_isr_handler_add(BTN,button_isr,NULL));
}
