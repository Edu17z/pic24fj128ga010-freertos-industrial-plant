#ifndef IO_H
#define	IO_H

#include <xc.h> 
#include <stdint.h>
#include "FreeRTOS.h"
#include "semphr.h"

void vADCConfig(void);

void vADCOn(void);

uint16_t usADCRead(void);

void vUARTConfig(void);

void vUARTOn(void);

void vUARTSendCharacter(char *pcString);

void vUARTSendString(char *pcString);

#endif	/* IO_H */

