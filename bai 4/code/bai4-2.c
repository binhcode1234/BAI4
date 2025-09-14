#include "stm32f10x.h"
volatile uint8_t led = 0; 
void TIM2_IRQHandler(void) {
    if (TIM_GetITStatus(TIM2, TIM_IT_Update) != RESET) {
        TIM_ClearITPendingBit(TIM2, TIM_IT_Update);
        if(led == 0) {
					GPIO_SetBits(GPIOC,GPIO_Pin_14);
					led =1 ;				
				}
				else{
					GPIO_ResetBits(GPIOC,GPIO_Pin_14);
					led = 0;
    }
}
		}

void TIM2_Init(void) {
    TIM_TimeBaseInitTypeDef TIM_config;
    NVIC_InitTypeDef NVIC_config;

    // B?t clock cho TIM2
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);

    // C?u hình Timer
    TIM_config.TIM_Period = 4999;              // ARR
    TIM_config.TIM_Prescaler = 7199;           // PSC
    TIM_config.TIM_ClockDivision = 0;
    TIM_config.TIM_CounterMode = TIM_CounterMode_Up;
    TIM_TimeBaseInit(TIM2, &TIM_config);

    // Cho phép ngat Update
    TIM_ITConfig(TIM2, TIM_IT_Update, ENABLE);

    // C?u hình NVIC cho TIM2
    NVIC_config.NVIC_IRQChannel = TIM2_IRQn;
    NVIC_config.NVIC_IRQChannelPreemptionPriority = 0;
    NVIC_config.NVIC_IRQChannelSubPriority = 1;
    NVIC_config.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_config);

    // Bat TIM2
    TIM_Cmd(TIM2, ENABLE);
}

void GPIO_Config(void) {
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);

    GPIO_InitTypeDef GPIO_CauHinh;
    GPIO_CauHinh.GPIO_Pin = GPIO_Pin_14;
    GPIO_CauHinh.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_CauHinh.GPIO_Speed = GPIO_Speed_2MHz;
    GPIO_Init(GPIOC, &GPIO_CauHinh);
}
int main(void) {
    GPIO_Config();
    TIM2_Init();
    while (1) {
       
    }
}
