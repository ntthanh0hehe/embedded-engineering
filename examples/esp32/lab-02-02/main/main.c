#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "esp_log.h"
static QueueHandle_t q;
static void producer(void *arg){
    (void)arg;
    uint32_t seq=0,dropped=0;
    for(;;){
        ++seq;
        if(xQueueSend(q,&seq,0)!=pdTRUE){
            ++dropped;
            ESP_LOGW("PROD","Dropped=%" PRIu32,dropped);
        }
        vTaskDelay(pdMS_TO_TICKS(200));
    }
}
static void consumer(void *arg){
    (void)arg;
    uint32_t seq;
    for(;;){
        if(xQueueReceive(q,&seq,portMAX_DELAY)==pdTRUE)
            ESP_LOGI("CONS","Seq=%" PRIu32,seq);
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}
void app_main(void){
    q=xQueueCreate(5,sizeof(uint32_t));
    if(!q) abort();
    if(xTaskCreate(producer,"prod",3072,NULL,4,NULL)!=pdPASS) abort();
    if(xTaskCreate(consumer,"cons",3072,NULL,4,NULL)!=pdPASS) abort();
}
