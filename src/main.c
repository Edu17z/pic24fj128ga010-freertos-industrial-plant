#include "FreeRTOS.h"
#include "user.h"
#include "task.h"

#pragma config FNOSC = PRI       // Oscilador primário SEM PLL
#pragma config POSCMOD = HS      // High Speed para 20MHz
#pragma config OSCIOFNC = OFF
#pragma config FCKSM = CSDCMD
#pragma config IESO = OFF

int main (void)
{
    // Aplica as configurações iniciais
    vConfigApp();
    
    // Cria as tasks
    xTaskCreate(vTaskUART, "Task_UART", 256, NULL, 2, NULL);
    xTaskCreate(vTaskADC, "Task_ADC", 256, NULL, 2, NULL);
    xTaskCreate(vTaskControl, "Task_Control", 256, NULL, 3, NULL);
    xTaskCreate(vTaskAlarmOverflow, "Task_Alarm", 256, NULL, 4, NULL);
    
    // Inicia o escalonador
    vTaskStartScheduler();
    
    for(;;)
    {
        
    }
}