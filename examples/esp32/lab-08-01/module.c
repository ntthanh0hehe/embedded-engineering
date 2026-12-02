#include <string.h>
#include <stdbool.h>
#include "mqtt_client.h"
#include "esp_crt_bundle.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#define CMD "lab/device01/cmd/led"
#define STATUS "lab/device01/status"
static QueueHandle_t commands;
static esp_mqtt_client_handle_t client;
static void on_mqtt(void *arg,esp_event_base_t base,int32_t id,void *data){
    (void)arg;(void)base;
    esp_mqtt_event_handle_t e=data;
    if(id==MQTT_EVENT_CONNECTED){
        esp_mqtt_client_subscribe_single(e->client,CMD,1);
        esp_mqtt_client_enqueue(e->client,STATUS,"online",0,1,1,true);
    }else if(id==MQTT_EVENT_DATA){
        if(e->retain||e->current_data_offset||e->data_len!=e->total_data_len)
            return; // Demo chỉ nhận lệnh nhỏ nguyên vẹn
        if(e->topic_len!=(int)strlen(CMD)||memcmp(e->topic,CMD,strlen(CMD))) return;
        bool on;
        if(e->data_len==2&&!memcmp(e->data,"on",2)) on=true;
        else if(e->data_len==3&&!memcmp(e->data,"off",3)) on=false;
        else return;
        // Queue length=1: giữ lệnh trạng thái mới nhất.
        xQueueOverwrite(commands,&on);
    }
}
esp_err_t mqtt_start(QueueHandle_t q,const char *uri,const char *user,const char *pass){
    if(!q||!uri||strncmp(uri,"mqtts://",8)) return ESP_ERR_INVALID_ARG;
    if(client) return ESP_ERR_INVALID_STATE;
    commands=q; // Caller tạo queue length=1, item sizeof(bool)
    esp_mqtt_client_config_t cfg={
        .broker.address.uri=uri,
        .broker.verification.crt_bundle_attach=esp_crt_bundle_attach,
        .credentials.username=user,
        .credentials.authentication.password=pass,
        .session.last_will={.topic=STATUS,.msg="offline",.qos=1,.retain=1}
    };
    client=esp_mqtt_client_init(&cfg);
    if(!client) return ESP_FAIL;
    esp_err_t rc=esp_mqtt_client_register_event(client,ESP_EVENT_ANY_ID,on_mqtt,NULL);
    if(rc==ESP_OK) rc=esp_mqtt_client_start(client);
    if(rc!=ESP_OK){esp_mqtt_client_destroy(client);client=NULL;}
    return rc;
}
