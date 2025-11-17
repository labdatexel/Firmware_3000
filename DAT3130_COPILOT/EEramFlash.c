/*************************************************************************
                         Funzioni per EEram da 256 byte

- Read_Seq(unsigned char Addr,unsigned char bcount, uns chr indice)



*************************************************************************/
//#include <pic.h>;
#include "valori2.h"; //definizione PuntX, ecc,ecc per extern 
#define  GIEs0 do{GIE=0;}while(GIE==1); //150302


void Bstart (void);
void Bstop (void);
void TX (unsigned char TxBuf);
void Bitout (unsigned char TxBuf);
bit  Bitin (void);

unsigned char  RX(void);
extern bit RxBit ;
//extern char Tipo_Com; //230301 
extern bit WrtCmdEE; //241101
unsigned char  RXEE(unsigned char _Addr); //160308

/*
#define	PORTBIT(adr, bit)	((unsigned)(&adr)*8+(bit))

static bit	sclk @	PORTBIT(PORTB, 6);
static bit	sdata @	PORTBIT(PORTB, 5);

#define	IOBIT_B(adr, bit)	((unsigned)(&adr)*8+(bit))

static bit	dir_sclk  @	IOBIT_B(TRISB, 6);
static bit	dir_sdata @	IOBIT_B(TRISB, 5);
*/

//unsigned char bank1 EEram[10]; //8+66+3+3+3

/******************************************************************
 legge bcount  byte
 a partire da Addr   in EEram
 li mette in indice (puntatore)
 usa le stesse subroutines di ReadEram()
*******************************************************************/

Read_Seq(unsigned char Addr,unsigned char bcount,unsigned char indice)
{
//flash 160308
unsigned char RxByte;




                              //looppa finche bcount = 0
         
        while (bcount != 0)     //diverso da zero
        {
        RxByte=RXEE(Addr);
        EEram[indice]=RxByte; //metti il byte ricevuto dove punta l'indice
        indice++;
		Addr++;
        bcount--;
	

        }
        

asm("nop");



}

//////////////////////////////////++++++++++++++++++++++++++++

  
void WrtEE(unsigned char Addr,unsigned char TxByte)
{ //flash 160308
EEPGD=0; //EEram data 
EEADR=Addr;  //indirizzo
EEDATA=TxByte;  //dato
WREN=1;  //abilita scrittura
GIEs0   //disabilita interrups
EECON2=0x55;
EECON2=0xAA;

WR=1;   //scrivi EEram
while (WR==1);  //aspetta che scriva


WREN=0;  //disabilita scrittura
GIE=1;  //abilita interrups  



}


//**********************************+++++++++++++++++++++++++++
unsigned char  RXEE(unsigned char _Addr)//040407 LEGGI eeRAM
{//flash 160308
unsigned char RxByte;

EEADR=_Addr;
EEPGD=0; //accedi alla EEram

RD=1; //leggi

//while(RD==1);
RxByte=EEDATA;

return RxByte;
}
//*********************************





//*********************************
//Wrt_seq(17,3,19) scrive in eeram 17,18,19 EEram[19],EEram[20],EEram[21]
//************
Wrt_Seq(unsigned char Addr,unsigned char bcount,unsigned char indice)
{
char i;
portb1=0;  //abilito scrittura 230103
	for (i=1;i<=bcount;i++)
	{ 
	WrtEE(Addr,EEram[indice]);  
	indice++;
	Addr++;
	}
portb1=1;   //disabilito scrittura 230103
}
//**********************************************************
