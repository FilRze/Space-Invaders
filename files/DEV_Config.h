/******************************************************************************
**************************Hardware interface layer*****************************
* | file      		:	DEV_Config.c
* |	version			:	V1.0
* | date			:	2020-06-17
* | function		:	Provide the hardware underlying interface	
******************************************************************************/
#ifndef _DEV_CONFIG_H_
#define _DEV_CONFIG_H_

#include "MKL05Z4.h"
#include <stdint.h>
#include <stdlib.h>

/**
 * data
**/
#define UBYTE   uint8_t
#define UWORD   uint16_t
#define UDOUBLE uint32_t

#define USE_SPI_4W 		1

//OLED GPIO
#define OLED_CS_0		PTA->PCOR = (1 << 5) //wyswietlacz aktywny
#define OLED_CS_1		PTA->PSOR = (1 << 5) //wyswietlacz nieaktywny

#define OLED_DC_0		PTB->PCOR = (1 << 7) //tryb komend
#define OLED_DC_1		PTB->PSOR = (1 << 7) //tryb danych

#define OLED_RST_0	PTB->PCOR = (1 << 6) //reset aktywny
#define OLED_RST_1	PTB->PSOR = (1 << 6) //reset nieaktywny

/*------------------------------------------------------------------------------------------------------*/

UBYTE 	System_Init(void);
void    System_Exit(void);

UBYTE 	SPI4W_Write_Byte(UBYTE value);

void Driver_Delay_ms(uint32_t xms);
void Driver_Delay_us(uint32_t xus);

#endif
