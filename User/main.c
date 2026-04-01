#include "stm32f4xx.h"
#include "FreeRTOS.h"
#include "task.h"

void LED_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct;


    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOF, ENABLE);

    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_9;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_OUT;
    GPIO_InitStruct.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStruct.GPIO_Speed = GPIO_Medium_Speed;
    GPIO_InitStruct.GPIO_PuPd = GPIO_PuPd_NOPULL;
    GPIO_Init(GPIOF, &GPIO_InitStruct);

    GPIO_SetBits(GPIOF, GPIO_Pin_9);
}

void LED_Task(void *pvParameters)
{
    while(1)
    {
        GPIO_ResetBits(GPIOF, GPIO_Pin_9 );
        vTaskDelay(500);

        GPIO_SetBits(GPIOF, GPIO_Pin_9);
        vTaskDelay(500);
    }
}

int main(void)
{
    SystemInit();
    LED_Init();

    xTaskCreate(LED_Task, "LED", 512, NULL, 1, NULL);
    vTaskStartScheduler();

    while(1);
}
