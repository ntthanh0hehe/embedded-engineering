#include <string.h>
#include <stdbool.h>
#include "esp_http_client.h"
#include "esp_crt_bundle.h"
#include "cJSON.h"
typedef struct {char data[1024];size_t len;bool overflow;} Body;
static esp_err_t on_http(esp_http_client_event_t *e){
    Body *b=e->user_data;
    if(e->event_id==HTTP_EVENT_ON_DATA && e->data_len>0){
        size_t n=(size_t)e->data_len;
        if(n>sizeof b->data-1-b->len){b->overflow=true;return ESP_FAIL;}
        memcpy(b->data+b->len,e->data,n);b->len+=n;b->data[b->len]=0;
    }
    return ESP_OK;
}
bool get_value(const char *url,double *value){
    if(!url||!value||strncmp(url,"https://",8)) return false;
    Body b={0};
    esp_http_client_config_t cfg={.url=url,.event_handler=on_http,.user_data=&b,
        .crt_bundle_attach=esp_crt_bundle_attach,.timeout_ms=5000,
        .disable_auto_redirect=true};
    esp_http_client_handle_t h=esp_http_client_init(&cfg);
    if(!h) return false;
    esp_err_t e=esp_http_client_perform(h);
    int status=esp_http_client_get_status_code(h);
    esp_http_client_cleanup(h);
    if(e!=ESP_OK||b.overflow||status<200||status>=300) return false;
    cJSON *root=cJSON_Parse(b.data);
    if(!root) return false;
    cJSON *v=cJSON_GetObjectItemCaseSensitive(root,"value");
    bool ok=cJSON_IsNumber(v);
    if(ok) *value=v->valuedouble;
    cJSON_Delete(root);return ok;
}
