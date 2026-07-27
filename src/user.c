#include "user.h"

SemaphoreHandle_t xUARTMutex;

SemaphoreHandle_t xAlarmSemaphore;

QueueHandle_t xSensorQueue;

MessageBufferHandle_t xUARTBuffer;

void vConfigApp(void)
{
    // Configura UART e ADC
    vADCConfig();
    vUARTConfig();
    
    // Define os LEDs como outputs
    TRISEbits.TRISE0 = 0; 
    TRISEbits.TRISE1 = 0;
    
    // Cria os objetos do SO
    xUARTMutex = xSemaphoreCreateMutex();
    xAlarmSemaphore = xSemaphoreCreateBinary();
    xSensorQueue = xQueueCreate(5, sizeof(uint16_t));
    xUARTBuffer = xMessageBufferCreate(10);
    
    // Liga UART e ADC
    vADCOn();
    vUARTOn();
}

void vTaskUART(void *pvParameters)
{
    uint16_t sString;
    
    char cLog[16];
    
    for(;;)
    {
        // Verifica se o buffer de mensagens possui algum dado
        if(xMessageBufferReceive(xUARTBuffer, &sString, 2, portMAX_DELAY) > 0)
        {
        
            sprintf(cLog, "Temp: %u\r\n", sString);

            // Tenta pegar o Mutex
            if(xSemaphoreTake(xUARTMutex, portMAX_DELAY) == pdTRUE)
            {
                vUARTSendString(cLog);

                // Devolve o Mutex
                xSemaphoreGive(xUARTMutex);
            }
        }
    }
       
}

void vTaskADC(void *pvParameters)
{
    uint16_t usSampleADC;
    
    uint16_t usLastSample = 0;
    
    for(;;)
    {
        // Guarda a amostra do ADC
        usSampleADC = usADCRead();
        
        // Faz a conversão para graus celsius de acordo com o LM35
        float fTemp = (usSampleADC * 5 / 1023.0) * 100.0;

        // Converte de novo para inteiro
        usSampleADC = (uint16_t)fTemp;
        
        // Verifica se a temperatura lida é a mesma que a anterior
        if(usSampleADC != usLastSample)
        {
            xQueueSend(xSensorQueue, &usSampleADC, portMAX_DELAY);
        }
        
        // Guarda valor da leitura atual
        usLastSample = usSampleADC;
    }
}

void vTaskControl(void *pvParameters)
{
    uint16_t usSampleADCReceived;
    
    for(;;)
    {
        // Pega um valor da fila
        xQueueReceive(xSensorQueue, &usSampleADCReceived, portMAX_DELAY);

        // Verifica se a temperatura está abaixo do limite
        if(usSampleADCReceived > MAX_TEMPERATURE)
        {
            xSemaphoreGive(xAlarmSemaphore);

            // Preempta a task
            taskYIELD();
        }
        else     
        {
            LATEbits.LATE0 = 0;
        }
        
        // Manda dado para o buffer da UART
        xMessageBufferSend(xUARTBuffer, &usSampleADCReceived, 2, portMAX_DELAY);
    }
}

void vTaskAlarm(void *pvParameters)
{
    char *pcString = "Alerta!";
    
    for(;;)
    {    
        // Tenta pegar o semáforo
        if(xSemaphoreTake(xAlarmSemaphore, portMAX_DELAY) == pdTRUE)
        {
        
            // Acende LED
            LATEbits.LATE0 = 1;

            // Tenta pegar Mutex
            if(xSemaphoreTake(xUARTMutex, portMAX_DELAY) == pdTRUE)
            {

                // Envia dados para a UART e libera Mutex
                vUARTSendString(pcString);

                xSemaphoreGive(xUARTMutex);
            }
        }
        
    }
}

void vTaskAlarmOverflow(void *pvParameters)
{
    for(;;)
    {    
        // tenta pegar o semáforo
        if(xSemaphoreTake(xAlarmSemaphore, portMAX_DELAY) == pdTRUE)
        {
            // Acende LED
            LATEbits.LATE0 = 1;
            
            // Chama a função de overflow
            vOverflowFunction();
        }
    }
}

void vApplicationStackOverflowHook(TaskHandle_t xTask, char *pcTaskName) 
{
    // Acende LED que indica overflow
    LATEbits.LATE1 = 1; 
    
    // Manda aviso para o monitor serial
    vUARTSendString("\r\n STACK OVERFLOW DETECTADO \r\n");
    vUARTSendString("Task com erro: ");
    vUARTSendString(pcTaskName); 
    
    for(;;)
    {
    }
}

void vOverflowFunction(void) 
{
    // Força alocação de valor alto para estimular overflow
    uint16_t usVal[280]; 
    usVal[270] = 0xAAAA; 
    
    taskYIELD();
}
