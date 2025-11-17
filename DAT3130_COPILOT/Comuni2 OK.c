//081015

#include "valori2.h"; //definizione PuntX, ecc,ecc per extern 
#include	<string.h> //230616 per memcmp

//#include <p19xxxx.h>       //processor header file 240610

void WAIT_4 (void);

#define BYTE unsigned char 

 typedef  struct   //IOCON.Bank=0
{
unsigned char IODIRA;// 1 = input				  00h
unsigned char IODIRB;     //       				  01H	
unsigned char IPOLA;    //polarita 1 = normale    02H
unsigned char IPOLB;   //						  03H	
unsigned char GPINTENA;  //	 0				      04h
unsigned char GPINTENB;  //	 0				      05h
unsigned char DEFVALA;  //	 0				      06h
unsigned char DEFVALB;  //	 0				      07h
unsigned char INTCONA;  //	 0				      08h
unsigned char INTCONB;  //	 0				      09h
unsigned char IOCONA;  //	 0				      0Ah
unsigned char IOCONB;  //	 0			          0Bh
unsigned char GPPUA;  //	//PULL UP	1=PULL UP 0CH
unsigned char GPPUB;  //	// PULL UP	    	  0DH
unsigned char INTFA;  //	 0				      0Eh
unsigned char INTFB;  //	 0				      0Fh
unsigned char INTCAPA;  //	0					  10H
unsigned char INTCAPB;  //	0					  11H
}ProgDefault_;

bit Reset_;//230616
void Read_Output(unsigned char Addr,unsigned char bcount,unsigned char *data);
void Wrt_Output(unsigned char Addr,unsigned char bcount,unsigned char *data);
void ScriviUscita(BYTE A, BYTE B);

unsigned int  Input_Read(unsigned char Addr);
unsigned int  LeggiInput(BYTE Chip);

void ScriviUscita(BYTE A, BYTE B)
{
ProgDefault_ ProgDefaultIn;//230616
const ProgDefault_ ProgDefault ={
0x0,0x0,
0,0,0,0,0,0,0,0,0,0,
0xff,    //pullup
0xff,
0,0,0,0,
};

A=~A;B=~B;

//*************210616 reset chip

LATCbits.LATC0=0;
/*
asm("nop");asm("nop");
asm("nop");asm("nop");
asm("nop");asm("nop");
asm("nop");asm("nop");
asm("nop");asm("nop");
asm("nop");asm("nop");

LATCbits.LATC0=1;

asm("nop");asm("nop");
asm("nop");asm("nop");
asm("nop");asm("nop");
asm("nop");asm("nop");
*/
//*********************



LATCbits.LATC1=0; // Cselect

Wrt_Output(0xA,1,0);  //IOCON.Bank=0
//Wrt_Output(0b01010101,1,0);  //IOCON.Bank=0
LATCbits.LATC1=1; // Cselect

asm("nop");asm("nop");
asm("nop");asm("nop");

LATCbits.LATC1=0; // Cselect
Wrt_Output(0,18,&ProgDefault);  //programma Chip
LATCbits.LATC1=1; // Cselect


//**********230616

LATCbits.LATC1=0; // Cselect //200616


 Read_Output(0,18,&ProgDefaultIn);


//if(ProgDefaultIn.IPOLA!=0){
if(memcmp(&ProgDefaultIn,&ProgDefault,8 /*18*/) ){
	asm("nop");
Reset_=1;
return;
}

LATCbits.LATC1=1; // Cselect //200616
//******************230616


asm("nop");asm("nop");
asm("nop");asm("nop");

LATCbits.LATC1=0; // Cselect
Wrt_Output(0x14,1,(&B));  //programma uscitaA
LATCbits.LATC1=1; // Cselect

asm("nop");asm("nop");
asm("nop");asm("nop");

LATCbits.LATC1=0; // Cselect
Wrt_Output(0x15,1,(&A));  //programma uscitaA
LATCbits.LATC1=1; // Cselect

asm("nop");asm("nop");
asm("nop");asm("nop");




}

//*******************************
void Wrt_Output(unsigned char Addr,unsigned char bcount,unsigned char *data)
{
unsigned char Dummy,i;

//070411	LATCbits.LATC8=0;  //160710

	//SPI2BUF = 0b01000000;  //write mode
	SSPBUF = 0b01000000;  //write mode
//SSPBUF = 0b011101010;  //write mode
	//while(!IFS2bits.SPI2IF);
WAIT_4 ();

//	while(!SSPIF);
	Dummy = SSPBUF;
//	SSPIF = 0;
	

	SSPBUF = Addr; //Address 
WAIT_4 ();
//	while(!SSPIF);
	Dummy = SSPBUF;
//	SSPIF = 0;





    for (i = 0; i < (bcount); i++)      // Loop through number of bytes
    {

	SSPBUF = (*data); //dati 
WAIT_4 ();
//	while(!SSPIF);
	Dummy = SSPBUF;
//	SSPIF = 0;		
			data++;

    }



//070411	LATCbits.LATC8=1;  //160710


} // end of HighDensPageWrite(...)


void WAIT_4 (void)
{
//	SSPBUF_=0XFF;
//	SSPIF=0;		//PIR1,3
//while (SSPIF==1);//150312

	while (SSPIF==0);       //ASPETTA CHE DIVENTI 1
//210616 ??? while( !BF ); //2101616 



asm("nop");asm("nop");asm("nop");asm("nop");asm("nop");asm("nop");
asm("nop");asm("nop");asm("nop");asm("nop");asm("nop");asm("nop");
//asm("nop");asm("nop");asm("nop");asm("nop");asm("nop");asm("nop");

	SSPIF=0;   //!!!!!!VA RESETTATO DOPO ALTRIMENTI CON INTERRUP

		//  LUNGHI SI BLOCCA PERCHE IL BYTE E' GIA USCITO E 
		   //SSPIF NON VA A UNO	

asm("nop");asm("nop");asm("nop");asm("nop");asm("nop");asm("nop");
asm("nop");asm("nop");asm("nop");asm("nop");asm("nop");asm("nop");

}
//--------------------

unsigned int  LeggiInput(BYTE Chip)
{
unsigned int Input;
 ProgDefault_ ProgDefaultIn;
const ProgDefault_ ProgDefault ={
0xff,0xff,
0,0,0,0,0,0,0,0,0,0,
0xff,    //pullup
0xff,
0,0,0,0,
};

//*************210616 reset chip
/*
LATCbits.LATC0=0;
asm("nop");asm("nop");
asm("nop");asm("nop");
asm("nop");asm("nop");
asm("nop");asm("nop");
asm("nop");asm("nop");
asm("nop");asm("nop");
LATCbits.LATC0=1;
asm("nop");asm("nop");
asm("nop");asm("nop");
asm("nop");asm("nop");
asm("nop");asm("nop");
*/
//*********************
	
LATCbits.LATC2=0; // Cselect 200616


Wrt_Output(0xA,1,0);  //IOCON.Bank=0

LATCbits.LATC2=1; // Cselect //200616
asm("nop");asm("nop");
asm("nop");asm("nop");
LATCbits.LATC2=0; // Cselect

Wrt_Output(0,18,&ProgDefault);  //programma Chip

LATCbits.LATC2=1; // Cselect //200616
asm("nop");asm("nop");
asm("nop");asm("nop");



//**********230616

LATCbits.LATC2=0; // Cselect //200616


 Read_Output(0,18,&ProgDefaultIn);


LATCbits.LATC2=1; // Cselect //200616

if(ProgDefaultIn.IPOLA!=0){
//if(memcpy(&ProgDefaultIn,&ProgDefaultIn,8/*18*/) ){
	asm("nop");
Reset_=1;
return;
}
//******************230616


LATCbits.LATC2=0; // Cselect

Input=Input_Read(0x12);  //leggi a e b


LATCbits.LATC2=1; // Cselect


return Input;
}
//*************************
unsigned int  Input_Read(unsigned char Addr)
{
BYTE Dummy;
	typedef struct
	{
	BYTE InpA;
	BYTE InpB;
	}InpByte_;
	
	union InpInt_
	{
	InpByte_ InpByte;
	unsigned int Input;
	}InpInt;


	SSPBUF = 0b01000001;  //read mode
	WAIT_4 ();
	Dummy = SSPBUF;
										

	SSPBUF = Addr; //Address 
	WAIT_4 ();
	Dummy = SSPBUF;


		SSPBUF = 0;
		WAIT_4 ();
        InpInt.InpByte.InpA = SSPBUF;  // 
		//IFS2bits.SPI2IF = 0;

		SSPBUF = 0;
		WAIT_4 ();
        InpInt.InpByte.InpB =SSPBUF; // 
		//IFS2bits.SPI2IF = 0;

    
	LATCbits.LATC2=1; // Cselect idem 200616

return InpInt.Input;
}
//****************************
//*******************************230616
void Read_Output(unsigned char Addr,unsigned char bcount,unsigned char *data)
{
unsigned char Dummy,i;

	SSPBUF = 0b01000001;  //read mode
WAIT_4 ();

	Dummy = SSPBUF;

	SSPBUF = Addr; //Address 
WAIT_4 ();
	Dummy = SSPBUF;


    for (i = 0; i < (bcount); i++)      // Loop through number of bytes
    {

		SSPBUF = 0;
		WAIT_4 ();
        *data =SSPBUF; // 		
			data++;

    }


} // end of HighDensPageWrite(...)
