/******************************************************************************
**************************Hardware interface layer*****************************
* | file      		:	DEV_Config.c
* |	version			:	V1.0
* | date			:	2020-06-17
* | function		:	Provide the hardware underlying interface	
******************************************************************************/
#include "DEV_Config.h"
#include "spi.h"

/********************************************************************************
function:	System Init
note:
	Initialize the communication method
********************************************************************************/
uint8_t System_Init(void)
{
		spi_init(SPI_MODE_0, 4000000, SPI_SIDE_MASTER); //inicjalizacja spi, 4MHz
    
    PORTA->PCR[5] = PORT_PCR_MUX(1); //ustawienie CS jako GPIO
    PORTB->PCR[7] = PORT_PCR_MUX(1); //ustawienie D/C jako GPIO
    PORTB->PCR[6] = PORT_PCR_MUX(1); //ustawienie RES jako GPIO

    PTA->PDDR |= (1 << 5);  //ustawenie CS jako wyjscie       
    PTB->PDDR |= (1 << 7) | (1 << 6); //ustawienie D/C i RES jako wyjscie

    return 0;
}

void System_Exit(void)
{
	 OLED_CS_1;
}
/********************************************************************************
function:	Hardware interface
note:
	SPI4W_Write_Byte(value) : 
		HAL library hardware SPI
		Register hardware SPI
		Gpio analog SPI
	I2C_Write_Byte(value, cmd):
		HAL library hardware I2C
********************************************************************************/
uint8_t SPI4W_Write_Byte(uint8_t value)
{
	return spi_master_write(value);
}

/********************************************************************************
function:	Delay function
note:
	Driver_Delay_ms(xms) : Delay x ms
	Driver_Delay_us(xus) : Delay x us
********************************************************************************/
void Driver_Delay_ms(uint32_t xms)
{
    while (xms--) {
        Driver_Delay_us(1000);
    }
}

void Driver_Delay_us(uint32_t xus)
{
    volatile uint32_t j;
    for(j=xus *4; j > 0; j--);
}
