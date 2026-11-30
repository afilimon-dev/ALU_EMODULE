#include "debug.h"
#include <stdint.h>
#include "alu_lut.h"

#define PORT_C (GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_2 | GPIO_Pin_3 | GPIO_Pin_4 |GPIO_Pin_5 | GPIO_Pin_6 | GPIO_Pin_7)
#define PORT_D (GPIO_Pin_2 | GPIO_Pin_3 | GPIO_Pin_4 | GPIO_Pin_5 )

void gpio_setup_in(void){

    GPIO_InitTypeDef gpio = {0};
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC,ENABLE);
    gpio.GPIO_Pin=PORT_C;
    gpio.GPIO_Mode=GPIO_Mode_IPD;
    GPIO_Init(GPIOC,&gpio);

}

void gpio_setup_out(void){

    GPIO_InitTypeDef gpio={0};
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOD,ENABLE);
    gpio.GPIO_Pin=PORT_D;
    gpio.GPIO_Mode=GPIO_Mode_Out_PP;
    gpio.GPIO_Speed = GPIO_Speed_10MHz;
    GPIO_Init(GPIOD,&gpio);
}

uint8_t isa_generate(){
    uint8_t state[8];
    uint8_t value=0;
    state[0]=GPIO_ReadInputDataBit(GPIOC,GPIO_Pin_0);
    state[1]=GPIO_ReadInputDataBit(GPIOC,GPIO_Pin_1);
    state[2]=GPIO_ReadInputDataBit(GPIOC,GPIO_Pin_2);
    state[3]=GPIO_ReadInputDataBit(GPIOC,GPIO_Pin_3);
    state[4]=GPIO_ReadInputDataBit(GPIOC,GPIO_Pin_4);
    state[5]=GPIO_ReadInputDataBit(GPIOC,GPIO_Pin_5);
    state[6]=GPIO_ReadInputDataBit(GPIOC,GPIO_Pin_6);
    state[7]=GPIO_ReadInputDataBit(GPIOC,GPIO_Pin_7);

    int pow=1;
    value+= pow*state[0];
    pow*=2;
    value+= pow*state[1];
    pow*=2;
    value+= pow*state[2];
    pow*=2;
    value+= pow*state[3];
    pow*=2;
    value+= pow*state[4];
    pow*=2;
    value+= pow*state[5];
    pow*=2;
    value+= pow*state[6];
    pow*=2;
    value+= pow*state[7];
    return value;
}
int main(void)
{   
   gpio_setup_in();
   gpio_setup_out();

    while(1){
        uint8_t idx=isa_generate();
        uint8_t value=lut[idx];
        uint16_t aprinse = (uint16_t)(value & 0x0F) << 2;
        GPIO_ResetBits(GPIOD, PORT_D & ~aprinse);
        GPIO_SetBits(GPIOD,aprinse);

    }
}
