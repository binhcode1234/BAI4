#include "stm32f10x.h"

void GPIO_Config(void) {
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);

    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_14;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_Init(GPIOC, &GPIO_InitStructure);

    GPIO_SetBits(GPIOC, GPIO_Pin_14);
}

void TIM2_Config(void) {
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);

    TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
    TIM_TimeBaseStructure.TIM_Period = 10000 - 1;       // ARR = 10000
    TIM_TimeBaseStructure.TIM_Prescaler = 7200 - 1;     // PSC = 7200
    TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;

    TIM_TimeBaseInit(TIM2, &TIM_TimeBaseStructure);
    TIM_Cmd(TIM2, ENABLE); 
}

int main(void) {
    GPIO_Config();
    TIM2_Config();

    uint8_t led_state = 0; // 0 = tat, 1 = sáng

    while (1) {
        if (TIM_GetFlagStatus(TIM2, TIM_FLAG_Update) == SET) {
           						 TIM_ClearFlag(TIM2, TIM_FLAG_Update); 

            if (led_state == 0) {
                GPIO_SetBits(GPIOC, GPIO_Pin_14); 
							led_state = 1 ;
            } else {
                GPIO_ResetBits(GPIOC, GPIO_Pin_14);  
                led_state = 0;
            }
        }
    }
}
