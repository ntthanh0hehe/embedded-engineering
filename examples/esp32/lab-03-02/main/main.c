#include <stdlib.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"
#include "esp_log.h"
static SemaphoreHandle_t lock,done;
static unsigned count;
static void run(void *arg){
    (void)arg;
    for(unsigned i=0;i<10000;i++){
        if(xSemaphoreTake(lock,portMAX_DELAY)==pdTRUE){
            ++count;
            xSemaphoreGive(lock);
        }
    }
    xSemaphoreGive(done);
    vTaskDelete(NULL);
}
void app_main(void){
    lock=xSemaphoreCreateMutex();
    done=xSemaphoreCreateCounting(2,0);
    if(!lock||!done) abort();
    if(xTaskCreate(run,"a",3072,NULL,4,NULL)!=pdPASS) abort();
    if(xTaskCreate(run,"b",3072,NULL,4,NULL)!=pdPASS) abort();
    xSemaphoreTake(done,portMAX_DELAY);
    xSemaphoreTake(done,portMAX_DELAY);
    ESP_LOGI("MUTEX","count=%u (expected 20000)",count);
}
