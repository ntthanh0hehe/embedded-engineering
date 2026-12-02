#include <string.h>
#include "driver/uart.h"
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#define PORT UART_NUM_2
#define LED GPIO_NUM_25
static void reply(const char *s){uart_write_bytes(PORT,s,strlen(s));}
static void command(const char *s){
    if(!strcmp(s,"led on")) {gpio_set_level(LED,1);reply("OK\r\n");}
    else if(!strcmp(s,"led off")) {gpio_set_level(LED,0);reply("OK\r\n");}
    else reply("ERR: led on | led off\r\n");
}
void app_main(void){
    gpio_config_t g={.pin_bit_mask=1ULL<<LED,.mode=GPIO_MODE_OUTPUT};
    ESP_ERROR_CHECK(gpio_config(&g));
    const uart_config_t c={.baud_rate=115200,.data_bits=UART_DATA_8_BITS,
        .parity=UART_PARITY_DISABLE,.stop_bits=UART_STOP_BITS_1,
        .flow_ctrl=UART_HW_FLOWCTRL_DISABLE,.source_clk=UART_SCLK_DEFAULT};
    ESP_ERROR_CHECK(uart_param_config(PORT,&c));
    ESP_ERROR_CHECK(uart_set_pin(PORT,17,16,UART_PIN_NO_CHANGE,UART_PIN_NO_CHANGE));
    ESP_ERROR_CHECK(uart_driver_install(PORT,1024,0,0,NULL,0));
    uint8_t buf[64]; char line[64]; size_t len=0; int discard=0;
    for(;;){
        int n=uart_read_bytes(PORT,buf,sizeof buf,pdMS_TO_TICKS(100));
        for(int i=0;i<n;i++){
            char ch=(char)buf[i];
            if(ch=='\r') continue;
            if(ch=='\n'){
                if(discard) reply("ERR: line too long\r\n");
                else {line[len]=0;command(line);}
                len=0;discard=0;
            }else if(!discard){
                if(len<sizeof line-1 && ch!=0) line[len++]=ch;
                else discard=1;
            }
        }
    }
}
