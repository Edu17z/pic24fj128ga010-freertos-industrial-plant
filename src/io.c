#include "io.h"

void vADCConfig(void)
{
    AD1PCFGbits.PCFG0 = 0;
    AD1CON2bits.VCFG = 0;
    
    // Usa o clock do sistema para fazer a amostragem e conversão
    AD1CON3bits.ADRC = 0;
    
    // Começa a conversão automaticamente quando a amostragem foi finalizada
    AD1CON1bits.SSRC = 0b111;
    
    // Amostragem começa automaticamente quando a ultima termina
    AD1CON1bits.ASAM = 1;
    
    AD1CON3bits.SAMC = 0b11111;
    
    // A conversão vai ser em inteiros
    AD1CON1bits.FORM = 0b00;
    
    // Gera interrupção a cada sequência concluída
    AD1CON2bits.SMPI = 0b0000;
    
    // Saída é um único buffer de 16 bits
    AD1CON2bits.BUFM = 0;
    
    
}

void vADCOn(void)
{
    // Liga o ADC
    AD1CON1bits.ADON = 1;
}

uint16_t usADCRead(void)
{
    uint16_t usDataADC;
    
    // Espera a conversão acabar
    while (AD1CON1bits.DONE == 0);
    
    usDataADC = ADC1BUF0;
    
    return usDataADC;
}

void vUARTConfig(void)
{
    // Um stop bit
    U1MODEbits.STSEL = 0;
    
    // 8 bits, sem paridade
    U1MODEbits.PDSEL = 0b00;
    
    // 16 clocks por bit, modo padrão
    U1MODEbits.BRGH = 0;
    
    // Calculado para baud rate de 9600, com frequência de 20MHz
    U1BRG = 64;
    
    // Desativa interrupções da UART
    IEC0bits.U1TXIE = 0;
    
}

void vUARTOn(void)
{
        
    // Ativa a UART
    U1MODEbits.UARTEN = 1;
    
    // Ativa para transmitir
    U1STAbits.UTXEN = 1;  
}

void vUARTSendCharacter(char *pcString)
{
    // Verifica se o buffer de transmissão está vazio
    while(U1STAbits.TRMT == 0);
    
    U1TXREG = *pcString;
}

void vUARTSendString(char *pcString)
{
    while(*pcString != '\0')
    {
        vUARTSendCharacter(pcString);
        pcString++; 
    };
}
