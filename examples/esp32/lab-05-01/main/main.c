#include <stdint.h>
#include <inttypes.h>
#include "nvs_flash.h"
#include "nvs.h"
#include "esp_log.h"
void app_main(void){
    ESP_ERROR_CHECK(nvs_flash_init());
    nvs_handle_t h;
    ESP_ERROR_CHECK(nvs_open("cfg",NVS_READWRITE,&h));
    uint32_t count=0;
    esp_err_t e=nvs_get_u32(h,"boots",&count);
    if(e!=ESP_OK && e!=ESP_ERR_NVS_NOT_FOUND){
        nvs_close(h);ESP_LOGE("NVS","%s",esp_err_to_name(e));return;
    }
    if(count<UINT32_MAX) ++count;
    e=nvs_set_u32(h,"boots",count);
    if(e==ESP_OK) e=nvs_commit(h);
    nvs_close(h);
    if(e==ESP_OK) ESP_LOGI("NVS","boots=%" PRIu32,count);
    else ESP_LOGE("NVS","write failed: %s",esp_err_to_name(e));
}
