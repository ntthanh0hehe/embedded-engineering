#include <stdlib.h>
#include <time.h>
#include "esp_netif_sntp.h"
#include "freertos/FreeRTOS.h"
#include "esp_log.h"
esp_err_t sync_time(void){
    esp_sntp_config_t cfg=ESP_NETIF_SNTP_DEFAULT_CONFIG("pool.ntp.org");
    esp_err_t e=esp_netif_sntp_init(&cfg); // Gọi một lần
    if(e!=ESP_OK) return e;
    e=esp_netif_sntp_sync_wait(pdMS_TO_TICKS(15000));
    if(e!=ESP_OK) return e;
    setenv("TZ","ICT-7",1);tzset();
    time_t now=time(NULL);struct tm tm;char s[32];
    localtime_r(&now,&tm);
    strftime(s,sizeof s,"%Y-%m-%d %H:%M:%S",&tm);
    ESP_LOGI("TIME","%s",s);return ESP_OK;
}
