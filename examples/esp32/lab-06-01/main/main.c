#include <stdlib.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/event_groups.h"
#include "esp_wifi.h"
#include "esp_event.h"
#include "esp_netif.h"
#include "nvs_flash.h"
#include "esp_log.h"
#define UP BIT0
#define DOWN BIT1
static EventGroupHandle_t eg;
static void event(void *arg,esp_event_base_t base,int32_t id,void *data){
    (void)arg;
    if(base==WIFI_EVENT && id==WIFI_EVENT_STA_START)
        xEventGroupSetBits(eg,DOWN);
    if(base==WIFI_EVENT && id==WIFI_EVENT_STA_DISCONNECTED){
        wifi_event_sta_disconnected_t *d=data;
        ESP_LOGW("WIFI","reason=%u",(unsigned)d->reason);
        xEventGroupClearBits(eg,UP);
        xEventGroupSetBits(eg,DOWN);
    }
    if(base==IP_EVENT && id==IP_EVENT_STA_GOT_IP){
        xEventGroupClearBits(eg,DOWN);
        xEventGroupSetBits(eg,UP);
    }
}
void app_main(void){
    ESP_ERROR_CHECK(nvs_flash_init());
    ESP_ERROR_CHECK(esp_netif_init());
    ESP_ERROR_CHECK(esp_event_loop_create_default());
    if(!esp_netif_create_default_wifi_sta()) abort();
    eg=xEventGroupCreate();if(!eg) abort();
    wifi_init_config_t init=WIFI_INIT_CONFIG_DEFAULT();
    ESP_ERROR_CHECK(esp_wifi_init(&init));
    ESP_ERROR_CHECK(esp_wifi_set_storage(WIFI_STORAGE_RAM));
    ESP_ERROR_CHECK(esp_event_handler_register(WIFI_EVENT,ESP_EVENT_ANY_ID,event,NULL));
    ESP_ERROR_CHECK(esp_event_handler_register(IP_EVENT,IP_EVENT_STA_GOT_IP,event,NULL));
    wifi_config_t cfg={.sta={.ssid="YOUR_SSID",.password="YOUR_PASSWORD",
                                  .threshold.authmode=WIFI_AUTH_WPA2_PSK}};
    ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));
    ESP_ERROR_CHECK(esp_wifi_set_config(WIFI_IF_STA,&cfg));
    ESP_ERROR_CHECK(esp_wifi_start());
    unsigned backoff=1000;
    for(;;){
        xEventGroupWaitBits(eg,DOWN,pdTRUE,pdFALSE,portMAX_DELAY);
        if(xEventGroupGetBits(eg)&UP) continue;
        vTaskDelay(pdMS_TO_TICKS(backoff));
        if(xEventGroupGetBits(eg)&UP) continue;
        esp_err_t e=esp_wifi_connect();
        if(e!=ESP_OK) xEventGroupSetBits(eg,DOWN);
        EventBits_t b=xEventGroupWaitBits(eg,UP|DOWN,pdFALSE,pdFALSE,pdMS_TO_TICKS(20000));
        if(b&UP){backoff=1000;ESP_LOGI("WIFI","IP ready");}
        else{
            backoff=backoff<16000?backoff*2:16000;
            if(!(b&DOWN)){esp_wifi_disconnect();xEventGroupSetBits(eg,DOWN);}
        }
    }
}
