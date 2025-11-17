//#include <pic.h>;
#include "valori2.h";//come valori1.h ma per strutt e unione extern

//extern unsigned char bank1 EEram[10];
//***************************** 
extern bit Neg;
extern float Uscita; 
extern bit FLAG00;
//extern char bank1  BuffTX[7];  

//void Putchar(unsigned char Tx_car);NON USATA 200101
//Trasf3(float *pMis);NON USATA 200101
//unsigned char RXCHAR();NON USATA 200101
Sprtf(float *In,char virg, char *pOut);
IntAsc(char N,unsigned int *S,char *pOut);
Atof(float *In,char *pOut);
char  AscInt (char *S);  //conversione da ascii a intero
AtofH(float *In,char *pOut); //come atof ma per esadecimale

//__CONFIG(0x07da); //121011
//__CONFIG(0x0fff); //261111 phase loc 4x

__PROG_CONFIG(1,0x07da); //121011
__PROG_CONFIG(2,0x1fff); //261111 phase loc 4x

/***************************************************************************
	Programmazione CPU
***************************************************************************/
Prog()
{
	asm ("CLRWDT");
//Watchdog--------------------------
	nTO=0;			//121011 T0 RESETTO BIT WATCHDOG
//	OPTION=0b11011111;
//	OPTION=0b11011101;
	 OPTION_REG=0b10001110; //wdt 110 prescaler 64*30 ms=1.92 sec
	
if(WDTCON!=0b00010011)
	WDTCON=0b00010011; // WDT On e 512 mS 161011
//if(WDTCON!=0b00011001)
//	WDTCON=0b00011001; // WDT On e 4 S 161011


		if((OSCCON&0b01110000)!=0b01110000) //8 mHZ 070408
				OSCCON=0b01110000; //8 mHZ pLL DISABIL
/*310117
		if((ANSELA&0b00111111)!=0) //ANalog alti digitali 
				ANSELA=0; //
		if((ANSELB&0b00111111)!=0) //ANalog alti digitali 
				ANSELB=0; //
*/

//310117
		if((ANSELA&0b00111111)!=0) //ANalog alti digitali 081015
				ANSELA=0; //

		if((ANSELB&0b00111111)!=0) //ANalog alti digitali 
				ANSELB=0; //

//090917		if((ANSELD&0b00111111)!=0) //ANalog alti digitali 081015
//090917				ANSELD=0; //

//090917		if((ANSELD&0b00000111)!=0) //310117
//090917				ANSELD=0; //
 

//310117


//-----121010
/*PORTB-----------------------------
				;
				;RB0	ALIM EEPROM               OUT
				;RB1	PIN7 EEPROM		  OUT
				;RB2	CS   A/D		  OUT	
				;RB3	DRDY A/D		  IN
				;RB4	RESET A/D		  OUT
				;RB5	SDA  EEPROM		  I/O
				;RB6	SCL  EEPROM		  OUT	
				;RB7	CIMP CONTROLLO BREAK_DOWN OUT		

*/
/*
//310117	PORTB=0b11100011; //write DISable 230301
	LATB=0b11101111; //310117
	//140917 TRISB=0b00100000; //081015
	TRISB=0b00100001;       //140917
*/
//****************************************************************		

//	DEL(10);		//RITARDO X MsEC PER STABILIZZARETENSIONI	
//	asm ("CLRWDT");
//*PORTA**********************************************************

//******************************************************
//solo per Pic16c76 16f76
/*
	ADCON0=0;  //DISAB. 	ADC
	ADCON1=0b00001111; // input digitali su portaA
*/

/*310117
		if((ANSELA&0b00111111)!=0) //ANalog alti digitali 081015
				ANSELA=0; //

		if((ANSELB&0b00111111)!=0) //ANalog alti digitali 
				ANSELB=0; //

		if((ANSELD&0b00111111)!=0) //ANalog alti digitali 081015
				ANSELD=0; //
*/
//*********************

/*
//	PORTA=0b00000000;	//
//	LATA= 0b00000000; //081015 led verde
//210117	LATA= 0b00010000; //081015 led verde
	LATA= 0b00011111; //310117
#ifdef dat4188
	TRISA=0b00010000;       //porta4 init
#else ifdef dat4148
	TRISA=0b00011111;
#endif   
*/  
	//DEL(10);
	asm ("CLRWDT");

//*PORTC**********************************************************
/*
				;RC0   a0       	OUT 7018
				;RC1   a1        	OUT 7018
				;RC2   a2		out 7018
				;RC3   SCLK SPI		OUT
				;RC4	Din  SPI	IN
				;RC5	Dout  SPI	OUT
				;RC6	TX   UART	OUT
				;RC7	RX   UART       IN
*/
	//PORTC=0b01101000;
	//TRISC=0b10010000;  //7018
//LATC=0b00001111; //081015 //\50917
//140917	TRISC=0b10010000;  //081015
//TRISC=0b10000000;  //140917
//090917 TRISD=0b11111111;  //081015 
//090917TRISE=0b00000000;  //081015
//090917LATEbits.LATE2=0;//310117



#ifdef dat4188
	LATB=0b11101111; //310117
	TRISB=0b00100001;       //140917
#endif
#ifdef dat4130
	LATB=0b11101111; //310117
	TRISB=0b00100001;       //250917
#endif
# ifdef dat4148
	LATB=0b11101111; //310117
	TRISB=0b10111111;     //250917
#endif   

//	portb0=1;            //alim eeprom
//	portb1=1;            // wrt disable        
//PORT A****************************************

#ifdef dat4188
	LATA= 0b00011111; //310117
	TRISA=0b00010000;       //porta4 init
#endif
#ifdef dat4130
	LATA= 0b00011111; //310117
	TRISA=0b00011111; //250917
#endif
#ifdef dat4148
	LATA= 0b00011111; //310117
	TRISA=0b00011111;
#endif   

//PORT C****************************************

#ifdef dat4188 //250917
	LATC=0b00001111; //081015 //\50917
	TRISC=0b10000000;  //140917
#endif
#ifdef dat4130 //250917
	LATC=0b00000000; //081015 //\50917
	TRISC=0b10000000;  //140917
#endif
#ifdef dat4148 //250917
	LATC=0b00001111; //081015 //\50917
	TRISC=0b10001111;  //140917
#endif


//*INTERRUP*******************************************************	

	INTCON=0;		//disab. tutti interrup
	PEIE=1;			//abil. interr. di sinistra
//	TMR2IE=1;		//abil. interr Timer2
//	TMR2IF=0;		//resetto IF del timer2

	//T1CON=0b00000101;	//tmr1on ecc
	T1CON=0b00100101;	//tmr1on ecc 261111 presc 1:4
	TMR1IF=0;		//abil. interr Timer1
  	TMR1IE=1;		//resetto IF del timer1

	RCIF=0;			//RESETTO INT UARTRX
	RCIE=1;			//ABILITO INTERR UARTRX 
//	TXIF=1;			//RESETTO INT UARTTX
//	TXIE=1;			//ABILITO INTERR UARTTX 
//*PWM***********************************************************	 

//	PR2=0xFF;
//	CCPR1L=0x44;
//	CCP1Y=0;		//CCP1CON.4=0;
//	CCP1X=0;		//CCP1CON.5=0
//	T2CON=0b00011110;	//PWM 150 HZ AGGIORN A 37.5 HZ
//	CCP1M3=1;		//CCP1CON.3=1;  CCP1 IN PWM
//	CCP1M2=1; 		//CCP1CON.2=1

/*UART**********************************************************	
		//2457600/64*(31+1)=1200	BRGH=0
		//2457600/64*(15+1)=2400	
		//2457600/64*(7+1)=4800	
		//2457600/64*(3+1)=9600	
		//2457600/64*(1+1)=19200	
		//2457600/64*(0+1)=38400	
****************************************************************					
		//3686400/64*(47+1)=1200       BRGH=0    	
		//3686400/64*(23+1)=2400	
		//3686400/64*(11+1)=4800    	
		//3686400/64*(5+1)=9600	
		//3686400/64*(2+1)=19200	
		//3686400/64*(0+1)=57600	

		//3686400/16*(5+1)=38400       BRGH=1    	
		//3686400/16*(3+1)=57600				
		//3686400/16*(1+1)=115200				
**************************************************/
/*
	BRGH=0;	
//	SPBRG=3;			//2457400/64*(3+1)=9600	
	SPBRG=47;			//29491200/64(47+1)=9600 081015	

	SPEN=1;				//ABILITO SERIALE
	SYNC=0;				//ASYNCRONO
	CREN=1;				//ABILITO RX
	TXEN=1;				//ABILITA TX
*/

RCIE=1 ;  	//RX INTERR 081015

TX9=0;
TXEN=1;
BRGH=0;
SYNC=0;

//Uart RX**********************************
SPEN=1;
CREN=1;

//*SPI*********************************************************	

	//SSPCON=0b00110010;		//fosc/64
/*140917	
if((SSPCON1&0b00111111)!=0b00111010)  //150312
	SSPCON1=0b00111010;	//sspcon on 261111
if(SSPADD!=63)
	SSPADD=63;
CKP=1;
CKE=0;
140917*/
SSPCON1=0; //140917
//************************************************************	

/*
	TRISA=0;
	TRISB=0x40;
	TRISC=0b10000000;   //0x80;
	PORTC=0b01000000;
	PORTB=0b00000001;	//POWER A EERAM 

	SPBRG=3;   //BAUD RATE =9600
	SYNC=0;		//ASINCRONO
	SPEN=1;		//AILITO SERIAL PORT ENABLE
	TXEN=1;		//ABILITO TX
	CREN=1;	        //ABILITO RX

OPTION=0b11011011;
*/
//---------------------------------------

/*  abilito timer0 fosc/4 /256  e watch dog*a 16 msec per 16************ 
PSA=1;
TOCS=0;		//watch dog su prescaler 16 per 16 mSec circa
PS0=0;		// div 16
PS1=1;
PS2=1;
*/


//******************************************************
//abilitazione interrup
//GIE=1;  //ABILITO INTERRUPS TUTTI
//T0IE=1;  //ABILITO INTERRUPS TIMER0


//*********************
}
unsigned int Trasf1(unsigned char A1, unsigned char A2)
{
unsigned int A3;
A3=(A1*256)+A2; 
return A3;
}
	


