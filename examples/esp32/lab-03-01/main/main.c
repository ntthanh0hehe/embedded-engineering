#include <stdlib.h>
#include "esp_timer.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
static TaskHandle_t worker;
static esp_timer_handle_t timer;
static void tick(void *arg){
    (void)arg;
    xTaskNotifyGive(worker); // callback dispatch TASK, không phải ISR
}
static void run(void *arg){
    (void)arg;
    int64_t last=esp_timer_get_time();
    for(;;){
        uint32_t n=ulTaskNotifyTake(pdTRUE,portMAX_DELAY);
        int64_t now=esp_timer_get_time();
        ESP_LOGI("TIMER","dt=%lld us, events=%lu",
                 (long long)(now-last),(unsigned long)n);
        last=now;
    }
}
void app_main(void){
    if(xTaskCreate(run,"worker",3072,NULL,5,&worker)!=pdPASS) abort();
    const esp_timer_create_args_t cfg={.callback=tick,.name="periodic"};
    ESP_ERROR_CHECK(esp_timer_create(&cfg,&timer));
    ESP_ERROR_CHECK(esp_timer_start_periodic(timer,100000));
}
