#include "MKL05Z4.h"
#include "DEV_Config.h"
#include "OLED_1in3.h"
#include "GUI_Paint.h"
#include "fonts.h"
#define S1_MASK	(1<<9)
#define MOD_MAX     40082
#define BLASTER_LEN 14

uint16_t	mod_curr=MOD_MAX;
uint16_t	ampl;

uint16_t Blaster_Tony[] = {600, 750, 950, 1200, 1500, 1850, 2250, 2700, 3200, 3800, 4500, 5300, 6200, 7000};
uint16_t Oktawa[]       = {1, 2, 4, 8, 16, 32, 64, 128};
uint8_t  Blaster[]      = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13};      
uint8_t  Blaster_W[]    = {3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3}; 
uint8_t  Blaster_Gap[]  = {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}; 
uint8_t  ton = 0;
int8_t   gama = 0;      
uint8_t  sekunda = 0;
uint8_t  gap_ton = 0;
uint8_t  on_off = 0;    
uint8_t  czas = 1;

void Klaw_S1_Init(void)
{
	PORTA->PCR[9] |= PORT_PCR_MUX(1);
	PORTA->PCR[9] |= PORT_PCR_PE_MASK | PORT_PCR_PS_MASK;
}
void PWM_Init()
{
	// Wybór odpowiedniej roli pinu portu B
	PORTB->PCR[8] |= PORT_PCR_MUX(2);		// LED R 	TPM0_CH3
	
	SIM->SCGC6 |= SIM_SCGC6_TPM0_MASK;				// Do³¹czenie sygna³u zegara do TPM0
	SIM->SOPT2 |= SIM_SOPT2_TPMSRC(1);			  // Wybierz Ÿród³o taktowania TPMx MCGFLLCLK=41943040Hz
	
	TPM0->SC &= ~TPM_SC_CPWMS_MASK;					//	TPM0 w trybie zliczanie "w przód"
	TPM0->SC |= TPM_SC_PS(5);								//	Dzielnik zegara wejœciowegoo równy 32; zegar=1310720Hz
	TPM0->MOD = 0xFFFF;	//	Rejestr MODULO=65535 - fwy=20Hz
	
	TPM0->CONTROLS[3].CnSC = TPM_CnSC_MSB_MASK|TPM_CnSC_ELSA_MASK;	//	TPM0, kana³ 3 (LED czerwony) tryb "Edge-aligned PWM Low-true pulses (set Output on match, clear Output on reload)"
	TPM0->CONTROLS[3].CnV = 0x0000;					// Wsó³czynnik wype³nienia pocz¹tkowo 0

}

void SysTick_Handler(void)	// Podprogram obs³ugi przerwania od SysTick'a
{
	
	if (on_off == 0)
		return;
	
	sekunda+=1;
	if(sekunda==czas)
	{
		switch(gap_ton)
		{
			case 0	:	
									czas=Blaster_W[ton];		
									mod_curr=Blaster_Tony[Blaster[ton]]/Oktawa[gama];			
									TPM0->MOD = mod_curr;
									ampl=(int)mod_curr/50;
									TPM0->CONTROLS[3].CnV = ampl;	
									TPM0->SC |= TPM_SC_CMOD(1);
									sekunda=0;
									gap_ton=1;
									break;
			case 1	:		TPM0->SC &= ~(TPM_SC_CMOD(3));
									TPM0->CNT=0;
									sekunda=0;
									czas=Blaster_Gap[ton];		
									ton+=1;
									if(ton==BLASTER_LEN)
									{
										ton=0;
										on_off = 0;
									}
									gap_ton=0;
									break;
		}
	}
}

static UBYTE SpaceInvaders[1024];

int main(void)
{
    
    System_Init();
		Klaw_S1_Init();
		PWM_Init();
    OLED_1IN3_Init();
    OLED_1IN3_Clear();
		 
		SysTick_Config(SystemCoreClock / 1000);

    Paint_NewImage(SpaceInvaders, OLED_1IN3_WIDTH, OLED_1IN3_HEIGHT, ROTATE_270, BLACK);
    Paint_SelectImage(SpaceInvaders);
    Paint_Clear(BLACK);

    for (int row = 0; row < 2; row++) {
        int y = 2 + row * 12;
        
        for (int col = 0; col < 5; col++) {
            int x = 28 + col * 16;
            
            if (row == 0) {
                Paint_DrawAlien2(x, y, WHITE); 
            } else {
                Paint_DrawAlien(x, y, WHITE);  
            }
        }
    }
		for(int col = 0; col < 3; col++){
				int x = 25 + col * 34;
					Paint_DrawRock(x, 40, WHITE);
		}

    Paint_DrawShip(59, 54, WHITE);

		
    OLED_1IN3_Display(SpaceInvaders);

    while (1) {
			if (!(PTA->PDIR & S1_MASK)) {           
            Driver_Delay_ms(10);                
            if (!(PTA->PDIR & S1_MASK)) {       
                on_off = 0;
                TPM0->SC &= ~(TPM_SC_CMOD(3));
                TPM0->CNT = 0;
                TPM0->CONTROLS[3].CnV = 0;
                ton = 0;
                gap_ton = 0;
                sekunda = 0;
                czas = 1;
                on_off = 1;                     
                while (!(PTA->PDIR & S1_MASK)) {
                }
                Driver_Delay_ms(10);         
            }
        }
    }
}