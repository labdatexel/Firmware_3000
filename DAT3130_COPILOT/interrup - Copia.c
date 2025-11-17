
#include "valori1.h";  //definizione AA,TT,idem a valori2.h per extern

extern bit Ricerca; //=1 durante messaggio per RTU
extern bit RicercaA;//per ASCII =0 se ricerco ';'
extern bit Rtu; //RTU o ASCII
extern bit Primo;
extern bit Cr;//ricevuto Cr
extern bit Delay; //delay ritardo tra rx e tx
extern bit PrimaVolta;//251111
extern bit FlagTX;     //291001 dice se stiamo trasmettendo bytes
extern bit WrtCmdEE;   //comando di scrittura 
extern bit Even;	//parita 110102
extern bit Odd;	//parita 110102
extern bit Mark;	//parita 110102
extern bit Space;	//parita 110102
extern unsigned char Cont1;  //timeout comandi
extern unsigned char Cont2;  //watch dog timer contatore
extern unsigned char Cont3;    //watch dog timer 

#ifdef dat4148
extern bit WrtLL; //140507b lettura 40009
extern bit Risposta; //011107
#endif


extern char Indice,I1,I2;//bufferRxe buffTX col suo indice e puntatore

extern char  Val;	//210102
extern char contSpace;//serve a trovare lo space
extern char cheksum;
extern char LungBuffTX;
extern char bank1 WrtL,WrtH;  //241101 indice alto e basso per wrt in eeram
extern unsigned char IndiceTX; //191011
extern char t4;//281201
extern char ValH; //190506
//081015 extern char Ntemp; //220906
extern char PosizNull;//011006

extern char bank1  BuffRX[27];//1 to 8  byte alla volta in scrittura 220906


struct tipostr  //struttura del Crc
{
unsigned char Crc_L;  //191011
unsigned char Crc_H;
};

unsigned char Temp1;
extern union tipo
{
struct tipostr Crc_X;
unsigned int Crc0; //e' unsigned perche rrf o rlf sono come /2 o *2
		   // entra sempre lo zero e non il segno	
}Crc1;

# define CrcL Crc1.Crc_X.Crc_L  
# define CrcH Crc1.Crc_X.Crc_H  
# define Crc  Crc1.Crc0    

//**********CRC

extern union tipo2
{
struct tipostr Valor;
unsigned int Valore;
}struA;

# define Valore1 struA.Valor.Crc_L  
# define Valore2 struA.Valor.Crc_H  
# define Valore  struA.Valore  

//***150714  081015
#define paritaRTU(s)	\
    Odd=0;Even=1;Space=0;Mark=0;\
	if(Space==1) TX9D=0;\
    else if(Mark==1) TX9D=1;\
    else{\
	I2=s;\
	parita(I2)\
      if((I2&0b00000001)){\
	      if (Even==1)\
		 TX9D=1;\
	      else if (Odd==1)\
		 TX9D=0;\
      }else {\
		if(Odd==1)TX9D=1;\
		else TX9D=0;\
		}\
	}



#define Crc16(Crc)  	\
Crc>>=1;if (Carry) Crc^=0xA001;\
Crc>>=1;if (Carry) Crc^=0xA001;\
Crc>>=1;if (Carry) Crc^=0xA001;\
Crc>>=1;if (Carry) Crc^=0xA001;\
Crc>>=1;if (Carry) Crc^=0xA001;\
Crc>>=1;if (Carry) Crc^=0xA001;\
Crc>>=1;if (Carry) Crc^=0xA001;\
Crc>>=1;if (Carry) Crc^=0xA001;


extern bit Init;
//*******
#define  GIEs0 do{GIE=0;}while(GIE==1); //150302
#define parita(a) a=(a>>4)^a;a=a^(a>>2);a=a^(a>>1);//calcolo parita

unsigned char Case0304(void);

unsigned char Case06(void);
unsigned char Case10(void);
unsigned char Case0102(void);
unsigned char Case05(void);
unsigned char Case0F(void);
unsigned char Case23(void);//290818


unsigned char parRTU(void); //150714 081015
unsigned char AA0;//150714
#if defined  dat4188 || defined dat4130 
//#define MaxReg 13 //191011 081015
#define MaxReg 15 //210116
#else ifdef dat4148
#define MaxReg 21 //191011 081015
#endif
//290316
union{   //290609
unsigned int Indir;
unsigned char IndChr[2]; 
}Indirizzo;
unsigned int NroRegistro ,Registro ; //031209
unsigned int Shift; //031209
unsigned char NroBit,NroBitI;
unsigned char NroBit,NroBitI,bits,Ind; //041209
unsigned int CoilScrivere ,ShiftCoil ; //041209

#define WORD  unsigned int
#define BYTE unsigned char
#define registroF Un1.registroF
extern BYTE ContrAdd (BYTE Comm,int Min ,int Max);
//BYTE ContrAdd (BYTE Comm,int Min ,int Max);

#define LocalBuffer BuffTX //serve a letture 1 e 2
BYTE Tempor,Tempor1,Tempor2;
//***290316

extern bit DpsWOn;//210716
extern BYTE AAL_; //210716

//************************************************************************
//			INTERRUP
//
//************************************** 100 BYTES**********************************
static void interrupt

UartRX(void)
{
//#pragma regsused w fsr pclath btemp  //limita i registri salvati POP PUSH

if (RCIF==1&&RCIE==1)
{
//porta5=1;//marios
//090917LATEbits.LATE0=0;//led RX 081015

		if(Rtu==0)goto AscII;
//ComLine=1;
//RCIE=0;
Ricerca=1;
goto intTimer1;//il primo carattere lo sincronizzo con RX dopo con Timer1
              //Timer1 si sincronizza coi dati ricevuti
} 		//durante la TX timer1IE e' disabilitato

	
//	if (TMR1IF==1)  //CCP1 INTERRUP OGNI 53.33 MsEC 2457600/8/14
if (TMR1IF==1&&TMR1IE==1) //A0001************
{
	if(Delay==1){//delay tra ricezione e trasmissione
	                //timer =6.66 mSec *(Cont1)+ 2.00 mS

//	if (Cont1>=2){
	if (Cont1>=TimDelay){
		Delay=0;
		Cont1=0;
		Cimp=1;//vai TX //150302
	//for (I1=0;I1<10;I1++) asm("nop");//261111 focopiatore lento
	for (I1=0;I1<50;I1++) asm("nop");//261111 focopiatore lento 040316
		goto a42bis;
		}else {
		Cont1++;
	        goto a42tris;
		}
	}
intTimer1:


	if (Rtu==0) goto IntTmr1AscII;
//121001RB4=1;
	TMR1ON=0;
//	TMR1H=253;     //64896 65536-640
//	TMR1L=140;   
        TMR1H=ValH;//190506  (l'interr prende 64 cicli ) 
        TMR1L=Val; //190506  
//      TMR1L=40;   
	TMR1ON=1;
	TMR1IF=0;
//121001RB4=0;
//*******************ricezione
	if(RCIF==1){ //A0002*****************************
	RCIF=0;
	BuffRX[Indice]=RCREG;
	contSpace=0;

//**************          CRC in Ricezione               *************
//121001	RB4=1;
	CrcL=CrcL^BuffRX[Indice]; //OR ex

			Crc16(Crc) //260906
            asm("nop");
	
//porta5=0;
//*******             FINE CRC in ricezione               ************

//		if(Indice>=41)//10 //se il buffer si riempie oltre lo stabilito 
//		if(Indice>=27)//10 //220906 se il buffer si riempie oltre lo stabilito 
		if(Indice>=26)//10 //31032022
		{
		contSpace=0;
		//250101Indice=0;
		goto a44; //scarica tutto
		}
	TMR1IE=1;
	Indice++;

if(Indice==4)
	asm("nop");

//121001	RB4=0;

	}//fine if ricezione* A0002********************************
	else{// else de rcif=1 di A0002

//VEDO SE NON ARRIVANO 3.5 CARATTERI 
	contSpace++;

		if(contSpace>=4) //or Indice>=11 
		{
		contSpace=0;
		//250102 Indice=0; 
	
	  		if(Ricerca==1){ //	
	  		Ricerca=0;
	  		RCIE=0;
	  		goto fine_messRX;//--------->> FINE MESSAGGIO RX --------->>>
	  		}
	  		else{
	  		goto a44bis; //resetta -->> USCITA TMR1 con Ricerca=0 Contspace>=4
	  		}
		}


	} //FINE ELSE DI A0002-------------

goto a43;  //esci da interrup tmr1 RCIF=1	 

	
}//--------- fine Timer1 interrup-A0001---------------------

goto IntTX;  //------------->>>>>>vai a gestire interrup di Trasmissione

//************************************************* 
AscII:

RCIF=0;
	CrcH=RCREG;  //100102
	CrcL=CrcH&0b01111111;  //salvo per parita  da 1 a 7 100102

/* TOLTO PER ORA PERCHE NON ME NE FACCIO NIENTE*********************
//100102 parita
//32 byte
if(Space==1) {
	if (CrcH&0b10000000) goto ErrPar;
	else goto Ok1;
}
if(Mark==1) {
	if (!(CrcH&0b10000000)) goto ErrPar;
	else goto Ok1;
}


	parita(CrcH) //100101 calcolo parita  17 byte
	
	if((CrcH&0b00000001)) { //se vero dispari Odd 
		if (Even==1) goto ErrPar; //dispari Odd
		else goto Ok1;
	}	
	else{
		if (Odd==1) goto ErrPar; //pari even
		else goto Ok1;
		
	}
	
ErrPar:	
asm("nop"); //--------------->> ERRORE PARITA IN rx
Ok1:
*/
//****100102  finr parita
	
	if (RicercaA==1)//A0004
	{
		
		//BuffRX[0]=RCREG;100101
		BuffRX[0]=CrcL;//100102
        	//250102 Indice=0;

         	if(BuffRX[0]==':'){
			RicercaA=0;			
			Cont1=0;   //timer caratteri ricevuti
         	          }
	}//fine if RicercaA==1 A0004
	else{//A0004  ricerca=0
	//-------------------------------------


		
//		  	if (Indice<=40)//A0006 
		  	if (Indice<=26)//A0006 220906 		  	
			{
			//CrcL=RCREG; //100102
			   if (CrcL==13) {
				  Cr=1;
			   }else{//CrlL diverso da 13


 	//------ trasformazione esadecimale in decimale per RX
//Rb4=1;
			if (Primo==1){
			//CrcL=RCREG;
	if (CrcL>='A') I2=(CrcL)-'A'+10;
	else I2=(CrcL)-'0';
			Primo=0;
			}else{
			//CrcL=RCREG;
	if (CrcL>='A') I1=(CrcL)-'A'+10;
	else I1=(CrcL)-'0';
	BuffRX[Indice]=I2*16+I1;
	cheksum=cheksum+BuffRX[Indice];
			Primo=1;
			Indice++;
			}
/////Rb4=0;
	//-------------------------------------
				}//fine else CrcL!=13


				if (CrcL==10&&Cr==1) 
				{		
				RCIE=0;  //DISABILITO INT RX
				RicercaA=1;//170601 fermo Cont1
			//	ComLine=1; //191200
// controllo cheksum-in Rx-----------**************************

	//cheksum=~cheksum+1; cheksum deve essere =0
	if (cheksum!=0)  goto a44;//fine messaggioTx non rispondo151201

// controllo cheksum-in Rx-----------**************************
//				TXIE=1;		//ABILITO INTERR UARTTX 
			goto fine_messRX;
	
               			}   //fine if BuffRx==13
               			else asm ("nop");
	               	}//fine indice <14			

			else  //iNDICE >14 A0006 
			{
			asm ("nop"); 
			goto a44;   ///default
			}


	}//fine di else a0004 ricerca=0


goto a43; //esci da interrup 
	
//***********************************************************
IntTmr1AscII:
//Rb4=1;
	//TMR1ON=0;
	//TMR1H=253;     //64896 65536-640
	//TMR1L=140;   
	//TMR1ON=1;
	TMR1IF=0;
	Cont1++;
	if (Cont1>250)Cont1=0;
/////Rb4=0;
goto a43;
//************************
IntTX: 
if (TXIF==1&&TXIE==1) goto a41;//150301

//!!!attenzione l'if deve uscire nel banco0 altrimenti sono dolori
//perche a41 lavora in banco0 .TXIE e' nel banko1
//if (RCIF==1) goto a42;//150301 
//if (TXIF==1) goto a41; //150301
//INTERRUP NON ABILITATI**150301******************************

//*******************************************************************
	//ICEPIC FA SCATTARE IL VETTORE DI INTERRUP QUALE NON LO SO !!!!!!!!!!

//!!!!!!!interrup non desiderarti goto a43

asm("nop");
//*****************************************************************
//*****************************************************************
//***************con zero comandi 4625 bye bank0=83 e bank1 =73 il 20/1001
fine_messRX:
//121001RB4=1;
TMR1IE=0;
//250102 Indice=0;
if (Rtu==0)Indice++; //250102
//porta5=0;
//******* address       

       if(Rtu==1&&Crc!=0){
			asm("nop");
						 goto a44;//151201
		}
	if(Init==1) CrcH=1; //260102 in init Address=01
	else {
if (DpsWOn==0) //210716
CrcH=AAL; 
else
CrcH=AAL_;
} //210716 

//***********Sync con Addres 255******280202
//	address  comando  registAdd        data
//	 0	 1         2-3             4-5
//       1       6         0 0             x x
//                          
//	 senza risposta  

if (BuffRX[0]==255){
	if (BuffRX[1]!=6)goto a44;//no risposta
	if (BuffRX[2]!=0)goto a44;
	if (BuffRX[3]!=0)goto a44;
/*
		BuffTX[50]=BuffTX[34]; //UscitaInt  in intero
		BuffTX[51]=BuffTX[35]; //
		BuffTX[52]=BuffTX[36]; //UscitaInt  in intero 2 byte
		BuffTX[53]=BuffTX[37]; //
		BuffTX[54]=BuffTX[38]; //UscitaInt  in intero 2 byte
		BuffTX[55]=BuffTX[39]; //
		BuffTX[56]=BuffTX[40]; //UscitaInt  in intero 2 byte
		BuffTX[57]=BuffTX[41]; //
		BuffTX[58]=BuffTX[42]; //UscitaInt  in intero 2 byte
		BuffTX[59]=BuffTX[43]; //
		BuffTX[60]=BuffTX[44]; //UscitaInt  in intero 2 byte
		BuffTX[61]=BuffTX[45]; //
		BuffTX[62]=BuffTX[46]; //UscitaInt  in intero 2 byte
		BuffTX[63]=BuffTX[47]; //
		BuffTX[64]=BuffTX[48]; //UscitaInt  in intero 2 byte
		BuffTX[65]=BuffTX[49]; //
*/
#if defined  dat4188 || defined dat4130
	BuffTX[23]=BuffTX[22];  //180706
#else ifdef dat4148
	BuffTX[32]=BuffTX[26];//040502
	BuffTX[33]=BuffTX[27];//040502
#endif



goto a44; //senza risposta	
}

//***********

	if (BuffRX[0]!=CrcH) goto a44;// fine messTX non rispondo 151201
//	if (BuffRX[0]!=AAL) goto a44;// fine messTX non rispondo 151201
	//if FlagComEsec==1;        // errore  sto lavorando
	//if WrtCmdEE=0;            idem
      
// fine address*************************




//*********************gestione comandi RX********************************
//*********************gestione comandi RX********************************
//*********************gestione comandi RX********************************

//if (BuffRX[0]!=AAL) goto a44;// fine messTX non rispondo 151201
//	BuffTX[0]=AAL;//151201 BuffRX[0];    //address
	BuffTX[0]=CrcH;//280102  //address

switch (BuffRX[1])
{
//************ comando 04**03*************
//	address  comando  starting Add  n.ro punti
//	 0	 1         2-3             4-5
//       1       4         0 0             0 2
//                         0 2             0 2 
//	 address comando  n.ro byte   xx  yy  
//	 0       1         2          3-4 5-6 
//	 1       4         4              

case(03):
case(04):

	Temp1=Case0304();
	if (Temp1==2)goto Excep02;
	else if (Temp1==7)goto Excep07;

goto a42;  //uguale a fare breaq//**************fine gestione comand0 04****************************

//************ comando 06 preset single register***************

//************ comando 06
//	address  comando  registAdd        data
//	 0	 1         2-3             4-5
//       1       4         0 9             x x
//                          
//	 address comando  registAdd        data  
//	 0       1         2 3             4 5 
//	 1       4         0 9             x x 

case (6):   

	Temp1=Case06();
	if (Temp1==2)goto Excep02;
	else if (Temp1==7)goto Excep07;


	
goto a42;  //uguale a fare breaq

//**************fine gestione comand0 01****************************

//************ comando 0X10 preset multiple register***************

//************ comando 0x10
//	address  comando  start Addre  n.ro register byteCoun   data1 data2
//	 0	 1         2-3             4-5          6       7-8    9-10
//       1       0x10      0 8             0-2          x       x x    y-y
//                          
//	 address comando  startAddress n.ro register  
//	 0       1         2 3             4 5 
//	 1       0x10      0 8             0-2 

case (0x10):    

	Temp1=Case10();
	if (Temp1==2)goto Excep02;
	else if (Temp1==7)goto Excep07;





goto a42;  //uguale a fare breaq

//**************fine gestione comando 0x10****************************

//************ comando 0X01 read coil status***************

//************ comando 0x01
//	address  comando  start Addre  n.ro points
//	 0	 1         2-3             4-5    
//       1       0x01      0 2             0-9    
//                          
//	 address comando  byte cont  coil 8-1  coil B-0  
//	 0       1         2              3       4 
//	 1       0x01      02             C2      A2 

case (0x01):    
case (0x02):    

	Temp1=Case0102();
	if (Temp1==2)goto Excep02;
	else if (Temp1==7)goto Excep07;

goto a42;  //uguale a fare breaq

//**************fine gestione comando 0x01****************************

//************ comando 0X05 force singol coil ***************

//************ comando 0x05
//	address  comando  coil Addre     data coils
//	 0	 1         2-3             4 - 5    
//       1       0x05      0 2             FF-00    
//                          
//	 address comando  coil address    data coil  
//	 0       1         2-3             4 - 5 
//	 1       0x05      0 2             FF  00 

case (0x05):    
	Temp1=Case05();
	if (Temp1==2)goto Excep02;
	else if (Temp1==7)goto Excep07;


goto a42;  //uguale a fare breaq

//**************fine gestione comando 0x0F****************************

//************ comando 0X0F force multiple coils  ***************

//************ comando 0x0F
//	address  comando  coil Add  quant.coil byte count   data coils
//	 0	 1         2-3         4-5        6            7 - 8    
//       1       0x0F      0 8         0 9        2            CD -01    
//                          
//	 address comando  coil add    quant.coil  
//	 0       1         2-3           4 - 5 
//	 1       0x0F      0 2           0   9 


case (0x0F):    

	Temp1=Case0F();
	if (Temp1==2)goto Excep02;
	else if (Temp1==7)goto Excep07;




goto a42;  //uguale a fare breaq

//************ comando 08*****Test********
//	address  comando  Data Diag.code   Data
//	 0	 1         2-3             4-5
//       1       7         0 0             0 2
//                          
//	 address comando  Data Diag.Cod    Data
//	 0       1         2-3             4-5
//	 1       7         0 0             0-2 

case (8):    //240102
if (Indice!=8) goto Excep07;//250102 solo 2 byte dopo
if (BuffRX[2]!=0) goto Excep02; //code =0
if (BuffRX[3]!=0) goto Excep02; //code =0

	BuffTX[1]=8;    // tipo comando
	BuffTX[2]=0;//BuffRX[2];    // Data Diag code
	BuffTX[3]=0; //BuffRX[3];    // 
	BuffTX[4]=BuffRX[4];    // Data 
	BuffTX[5]=BuffRX[5];    // Data
	LungBuffTX=6;
	Valore1=5;//201001
	Valore2=5;

	goto a42;


//*********************************
//290818

//************ comando 0x17*************  100809 
//	address  comando  starting AddRead   puntiRead StartAddWRT puntiWRT  N.roByteWrt  data1   data2 ...
//	 0	       1            2-3             4-5       6-7         8-9       10   	  11-12   13-14   ...	
//   127	   23           0 2             0 2       0 1         0 2        4         x x     y y
//                          
//	 address comando  byteCount  Value1   Value2 ....
//	 0       1         2          3 4      5-6  ....
//	 127     0x17      5          x x      y y  ....

#if defined dat4188 || defined dat4130
case (0x17):    

	Temp1=Case23();
	if (Temp1==2)goto Excep02;
	else if (Temp1==7)goto Excep07;





goto a42;  //uguale a fare breaq
#endif
//*********290818


default:

//**********
Excep01: //
	BuffTX[2]=01;           //funzione inesistente
goto escia;
//**********
Excep02: //
	BuffTX[2]=02;           //funzione negative Acnowledge
goto escia;
//*********
Excep07: //
	BuffTX[2]=07;           //funzione negative Acnowledge
goto escia;
//*********
escia:

WrtH=0;WrtL=0;
WrtCmdEE=0;
 // non trovato comando abortire !!!!!!!goto xx
//	BuffTX[0]=AAL;//151200 BuffRX[0];    //address
	BuffTX[1]=BuffRX[1]|0b10000000;     // exeption code
//	BuffTX[2]=01;           //funzione inesistente
	LungBuffTX=3;
	Valore1=4;
	Valore2=4;

}// fine switch sui comandi

//*****************************fine gestione messaggio  RX*************
//*****************************fine gestione messaggio  RX*************
//*****************************fine gestione messaggio  RX*************
a42:
#ifdef dat4148
Risposta=1;//011107
#endif
Cont2=0;//020102 arrivato carattere resetto watch dog
//Indice=0;
Delay=1;    //delay  es: TMR1H=240 e TMRIL=0 danno ritardo di
Cont1=0;    //         65536-61440=4094 Foscill/4 =6.66 mSec @ 2.4576 Mhz
a42tris:    //         Count1=2 per cui ritardo totale=(Cont1)*6.66+2.00 =15.3mSec
	TMR1ON=0;
//if(TimDelay==0){ //tempi multipli di TimDelay
//020202	TMR1H=252;//2.00 mSec  solo se Timer delay=0     
	//TMR1H=247;//2.00 mSec  a 4915200     
    //    TMR1H=ValH;//190506 questo ritardo lo fa sempre dopo che ha finito di ricevere    
//}else 	TMR1H=240;//6.66 mSec     
//      TMR1L=0;   //190506
    //    TMR1L=Val; //190506 

//*******251111
if(PrimaVolta==1){
TMR1H=255;  //il piu corto possibile
TMR1L=0;
PrimaVolta=0;
}else{
TMR1H=242;//2.00 mSec  a 7372800 //251111 138.88 uSec * 14.4 
TMR1L=50;
}
//****251111


	TMR1ON=1;
	TMR1IF=0;
	TMR1IE=1;
goto a43;   //delay
		//-------------

a42bis:
Crc=0xffff;
IndiceTX=0;
FlagTX=1;
TXIE=1;
TMR1IE=0; 
if(Rtu==0)
{
cheksum=0;
Primo=1;
//TXREG=':';
I2=':';
TMR1IE=0;

goto a46; 
}
//**************************************************************************
//***********interrup di*******TRASMISSIONE ********************************
//**************************************************************************
a41:  //Trasmissione in atto
	
if (IndiceTX==Valore1)IndiceTX=Valore2; //201001 AAA1
  	
//  if (IndiceTX<=65)  //buffer VEDI TABELLA DAT3010      A0008  
//  if (IndiceTX<=67)  //buffer VEDI TABELLA DAT3010 180403  
 // if (IndiceTX<=83)  //buffer VEDI TABELLA DAT3018r 220906 
	if (IndiceTX<=91+64)  //buffer VEDI TABELLA DAT3018r 191011
  {

//***********************  CRC in  trasmiss *****************************
if(Rtu==1){//A0007
	if (IndiceTX==LungBuffTX) goto FineMessTX;	

CrcL=CrcL^BuffTX[IndiceTX]; //OR ex

			Crc16(Crc) //260906

//*******150714  081015
//paritaRTU(BuffTX[IndiceTX]);
AA0=BuffTX[IndiceTX];
Temp1=parRTU();
//BuffTX[IndiceTX]=AA0; 
//150714
//090917LATEbits.LATE1=0;//led TX 081015
		TXREG=(BuffTX[IndiceTX]);
		IndiceTX++;

}else{ //cheksum in TX A0007
//090917 LATEbits.LATE1=0;//led TX 081015 010716
/////Rb4=1;
//110102   !!!!modificato tutto 
	if (IndiceTX>LungBuffTX) goto FineMessTXA; //trasmetti CR e LF
	if ((IndiceTX==LungBuffTX&&Primo==1)) {
	CrcL=~cheksum+1;
	}
	//	      LunBuffTX-1  LungBuffTX    LungBuffTX+1
	//         |              |           |
	//indiceTX |   trasm Dati |  Creo LRC |   fine messaggio
	//                        |e lo Trasm |
	  
if (IndiceTX<LungBuffTX)CrcL=BuffTX[IndiceTX]; //solo quando trasm dati 

	if(Primo==1){
	I2= CrcL/16;
	I1=I2;
	Primo=0;
 cheksum=cheksum+CrcL;
	}else
	{
	I2= CrcL-I1*16;
	Primo=1;
	IndiceTX++;
	}//----fine primo
	
	if (I2>=10) I2=I2+'A'-10; 
	else I2=I2+'0';

//cheksum=cheksum+I2;
//////Rb4=0;
a46:
//	TXREG=I2;

//    110102********
	if(Space==1) {I2&=0b01111111;goto salto;} //none Space = 8 bit
	if(Mark==1){ I2|=0b10000000;goto salto;} // Mark
 //even o odd

	CrcH=I2;  //salvo dto tx //110102 NON SPORCARE I1 ne CrcL	
	parita(CrcH) //110102 calcolo parita

	if((CrcH&0b00000001)){  // Vero=Uni= dispari
		if (Even==1) I2|=0b10000000; // diventa pari even
	}else {//Uni = pari
		if (Odd==1) I2|=0b10000000; // diventa dispari odd

	}
salto:
	TXREG=I2;

//      110102 **************

/*
	CrcH=I2;  //salvo dto tx //110102 NON SPORCARE I1 ne CrcL
	
	parita(CrcH) //110102 calcolo parita
	
	if((CrcH&0b00000001)) { //even
	TXREG=I2|=0b10000000;
	}else TXREG=I2&0b01111111;
*/
		//IndiceTX++;

//Rb4=0;

asm("nop");
}//A0007
//*******                 FINE CRC in trasmissione           ************



//121001RB4=0;
//ComLine=0;

/**********
if(Rtu==1){
		TXREG=(BuffTX[IndiceTX]);
		IndiceTX++;
}

************/
  }//A0008
  else 
  {
asm("nop");  //se indicetx >=49
FineMessTX:

	//aggiungo i due CrcL e CrcH---------

	//*******150714 081015


//paritaRTU(CrcL);
AA0=CrcL;
Temp1=parRTU();
//CrcL=AA0;

//*************150714
	
		TXREG=CrcL;

	while (TRMT==0)//191200
	{
	}	

//*******150714 081015
//paritaRTU(CrcH);
AA0=CrcH;
Temp1=parRTU();
//CrcH=AA0;
//150714

		TXREG=CrcH;
	while (TRMT==0)//191200
	{
	}	
/*	
		TXREG=0xff; //carattere spurio
	while (TRMT==0)//191200
	{
	}
*/
FineMessTXA:
if(Rtu==0){

//110102	  18 BYTE

	CrcH=13;CrcL=10; //none 8 bit e space 
	if(Mark==1){CrcH=141;CrcL=138;}
	if(Even==1){CrcH=141;} //pari
	if(Odd==1){CrcL=138;}  //dispari

		TXREG=CrcH;
	while (TRMT==0)//191200
	{
	}	
		TXREG=CrcL;
	while (TRMT==0)//191200
	{
	}	



/*
		TXREG=13;
	while (TRMT==0)//191200
	{
	}	
		TXREG=10;
	while (TRMT==0)//191200
	{
	}	
*/
}

TXIE=0;
FlagTX=0; //291001
#ifdef dat4148
Risposta=0; //011107
#endif

//************************Uscita default **************
a44:
//	asm("nop");
	//ComLine=0;  //vai in RX 191200		 
/*	
                for (I2=0;I2<=14;I2++)  // svuoto buffer RX
		{
		BuffRX[I2]=' ';
		}
*/
//************************
a44bis:
	Indice=0;
	IndiceTX=0;
	TXIE=0;			//disABILITO INTERR UARTTX 
        
Crc=0xffff;
	RCIF=0; //eventuale ricezione spuria
//se Cnt==1 no
	TMR1ON=0;
//	TMR1H=253;     //64896 65536-640
//	TMR1L=140;
        TMR1H=ValH;//190506
        TMR1L=Val;//190506
	TMR1ON=1;
//se cnt==1 no
	TMR1IF=0;
	TMR1IE=1;
	RCIF=0;
	RCIE=1;
	contSpace=0;
	Ricerca=0;
	RicercaA=1;
	cheksum=0;
	Primo=1;
	Cr=0;
//porta5=0;//marios

//17032022
unsigned char rr,r;
r=(SPBRG)*4;
for (rr=0;rr<r;rr++)
{
asm("nop");asm("nop");asm("nop");
}

//17032022

	Cimp=0;  //vai in RX 191200	150302	 
PrimaVolta=1;//251111
 }//fine if else A0008



a43:
//porta5=0; //a 9600 0.2 mSec per gestire comando 04
asm ("nop");

}



//****************************** FINE INTERRUP  **************************
//****************************** FINE INTERRUP  **************************
//****************************** FINE INTERRUP  **************************

unsigned char Case0304(void){
//************ comando 04**03*************
//	address  comando  starting Add  n.ro punti
//	 0	 1         2-3             4-5
//       1       4         0 0             0 2
//                         0 2             0 2 
//	 address comando  n.ro byte   xx  yy  
//	 0       1         2          3-4 5-6 
//	 1       4         4              


#if defined dat4188 || defined dat4130

//	BuffTX[0]=AAL;//151201 BuffRX[0];    //address

	BuffTX[1]=BuffRX[1];    // tipo comando

if (Indice!=8) return 7;//250102
/*
if (BuffRX[2]!=0) goto Excep02; //start address tra 0 e 15
if (BuffRX[3]>=15) goto Excep02;

if (BuffRX[4]!=0) goto Excep07; //punti tra 1 e 16
if (BuffRX[5]>=17) goto Excep07;
if (BuffRX[5]==0) goto Excep07;

if (BuffRX[3]+BuffRX[5]>=16) BuffRX[5]=16-BuffRX[3];//blocco TX a address16
*/
//***
//indirizzi   0....15      80....87
//            0....15      16....23

if (BuffRX[2]!=0)  return 2; //start address tra 0  e 255
if (BuffRX[4]!=0)  return 2; //punti tra 1 e 16
//241201 if (BuffRX[5]>=17) goto Excep07;  //non piu di 16 alla volta
//if(!((BuffRX[5]>=1)&(BuffRX[5]<=30))) goto Excep02;//9 N.ro punti 20<----
if(!((BuffRX[5]>=1)&(BuffRX[5]<=MaxReg))) return 2;//9 N.ro punti 20<----220906
Valore1=BuffRX[3]+BuffRX[5];//5
//	if((BuffRX[3]>=0)&(BuffRX[3]<=29)){//13 start tra 0 e 29
	if((BuffRX[3]>=0)&(BuffRX[3]<=MaxReg-1)){//13 start tra 0 e 37 220906
	//	if (Valore1>30) BuffRX[5]=30-BuffRX[3];
		if (Valore1>MaxReg) BuffRX[5]=MaxReg-BuffRX[3]; //220906
	}  /*else if((BuffRX[3]>=80)&(BuffRX[3]<=87)){//13 start tra 81 e 88
		if (Valore1>=88) BuffRX[5]=88-BuffRX[3];
		BuffRX[3]-=64;//scalo da 80 a 16
	
	} */else   return 2;




	BuffTX[2]=BuffRX[5]*2; //n.ro byte count massimo 32
//if (Rtu==0) BuffTX[2]=BuffTX[2]*2; // in ASCII i byte sono doppi non vero

	Valore1=3;//201001
//	Valore2=2*BuffRX[3]+3;//201001     //7
        Valore2=2*BuffRX[3]+Valore1+3;//201001   offset
	
//	LungBuffTX=3+BuffRX[5]*2+2*BuffRX[3];  //    //11
	LungBuffTX=Valore2+BuffRX[5]*2;  //    //11    5

#else ifdef 4148
	BuffTX[1]=BuffRX[1];    // tipo comando

if (Indice!=8) return 7;//250102

if (BuffRX[2]!=0) return 2; //start address tra 0  e 255
if (BuffRX[4]!=0) return 2; //punti tra 1 e 16

#define Max 21  //011107 indirizzo massimo e minimo che mi puo chiedere
#define Min 0
CrcL=BuffRX[3]; 			//indirizzo minimo richiesto
CrcH=BuffRX[3]+BuffRX[5]-1; //indirizzo Massimo richiesto

if (CrcH<Min)	return 2; //fuori dal range
if (CrcL >Max)   return 2;

if (CrcL<=Min) 	CrcL=Min; //range minore
if (CrcH>=Max)	CrcH=Max;


/*
Valore1=BuffRX[3]+BuffRX[5]-1; //140507b indice massimo di scrittura
if((BuffRX[3]<=14)&(Valore1>=14)) WrtLL=1; //140507b se indice >=9 sto leggendo 40009
else WrtLL=0; //140507b
*/

	WrtL=CrcL; //Indirizzo minimo letto
	WrtH=CrcH; //indirizzo massimo letto
WrtLL=1; //e' stato letto registro  230216

	BuffTX[2]=(CrcH-CrcL+1)*2; //n.ro byte da trasmettere
	

	Valore1=3;//201001

        Valore2=2*CrcL+Valore1+3;//201001   offset
	

	LungBuffTX=Valore2+BuffTX[2];  //    //11    5

#endif

return 0;
}
//*********03 04--------------------------------
//*********03 04--------------------------------
//*********03 04--------------------------------

unsigned char Case06(void){

if (Indice!=8) return 7;//250102

//	BuffTX[0]=AAL;//151201 BuffRX[0];    //address
	BuffTX[1]=6;          // tipo comando
//if (BuffRX[2]!=0) goto errore;
// ContrASC1(9,BuffRX[3],23)  se indirizzo compreso tra 9 e 23 OK

//indirizzi   0....15      80....87 211201
//            0....15      16....23
//if indice !=

if (BuffRX[2]!=0) return 2; //start address tra 0  e 255

if(!ContrAdd (0x06,BuffRX[3],BuffRX[3]))//240316
return 2;//240316

        Valore1=BuffRX[3]+3;//offset
        Valore1=Valore1*2;

//211201                         
//if (BuffRX[3]==9){ //coils	290302 tolto masc_coil

//	BuffTX[Valore1]=BuffRX[4];  //valore data LOW 
//	BuffRX[5]&=(~masc_CoilH); //METTO ZERO DOVE NON SCRIVO
//	BuffTX[Valore1+1]&=(masc_CoilH);//metto zero dove scrivero
//	BuffTX[Valore1+1]|=BuffRX[5];
//	WrtCmdEE=1;
//}else{
//	CrcL=BuffRX[3];
	CrcL=Valore1;
//	if (CrcL>81) return 2; //220906 da fare su tutti!!!!!!!
	//240316 if (CrcL>=(MaxReg*2+6)) return 2; //220906 da fare su tutti!!!!!!! 191011 //230216
//240316	if (!((CrcL>=32&&CrcL<=65)||(CrcL>=8&&CrcL<=11))){//sui nand 11 da 0
	if (1){//230216 scrivi tutto
	BuffTX[Valore1]=BuffRX[4];  //valore data LOW 
	BuffTX[Valore1+1]=BuffRX[5];  //valore data High 
	WrtCmdEE=1;
	}else   return 2;
//}
//211201



	BuffTX[2]=0;//register add high   
	BuffTX[3]=BuffRX[3];//register add high   

	Valore2=Valore1;
	Valore1=4;
	LungBuffTX=Valore2+2;

	WrtL=BuffRX[3]; //241101
	WrtH=WrtL ;     //241101
//	WrtCmdEE=1;     //241101 comando di scrittura 211201
	return 0;
}
//-----------------06
//-----------------06
//-----------------06


unsigned char Case10(void){

//#ifdef dat4188

        Valore2=BuffRX[5]*2; //n.ro registri 250102
Indice=Indice-Valore2;
if (Indice!=9) return 7;//250102 solo 2 byte dopo

//	BuffTX[0]=AAL;//151200 BuffRX[0];    //address
	BuffTX[1]=0x10;          // tipo comando
//se lunghezza messaggio > xx no OK
//if (BuffRX[2]!=0) goto errore;
// ContrASC1(9,BuffRX[3],23)  se indirizzo compreso tra 1 e 16 OK
// se BuffRX[3]+BuffRX[5]     se fine indirizzo compreso tra 1 e 16 OK

//indirizzi   0....15      80....87 211201
//            0....15      16....23
//if indice !=

if (BuffRX[2]!=0) return 2; //start address tra 0  e 255
if (BuffRX[4]!=0) return 2; //punti tra 1 e 16
//241201 if (BuffRX[5]>=17) goto Excep07;  //non piu di 16 alla volta
//if(!((BuffRX[5]>=1)&(BuffRX[5]<=16))) goto Excep02;//9 N.ro punti tra 1 e 16

//230216 if(!((BuffRX[5]>=1)&(BuffRX[5]<=8))) return 2;//9 N.ro punti tra 1 e 8 220906
//Valore1=BuffRX[3]+BuffRX[5];//5
//	if (Valore1>MaxReg)  return 2; //220906 240316


if(!ContrAdd (0x10,BuffRX[3],(BuffRX[3]+BuffRX[5]-1)) )//240316
return 2;//240316


/*220906
        if((BuffRX[3]>=0)&(BuffRX[3]<=19)){// start tra 0 e 19
                if (Valore1>20) BuffRX[5]=20-BuffRX[3];
	}  
	 else  goto Excep02;

*/


        Valore1=3+BuffRX[3]; //offset 3+0
        Valore1=Valore1*2;   //START ADDRESS 3*2=6

for (I2=0;I2<Valore2;I2++){  //211201 fatto byte a byte 
	     //!!!Attenzione ritardo 1.24 mSec a 2.5Mega	
     //togliere in a42bis questo delay oppure fare trasferimento byte
     // fuori dall'interrup 
	CrcL=Valore1+I2;//indice BuffTX
	CrcH=7+I2;//indice BuffRX

	   //if (CrcL!=42){//CoilH  290302tolto masc_coil
	    //230216   if (!((CrcL>=8&&CrcL<=11)||(CrcL>=32&&CrcL<=65))){//sui nand 11 da 0
		if(1){//230216
		BuffTX[CrcL]=BuffRX[CrcH];  //scrivo registri
	       }
	    //}else{			
	//	BuffRX[CrcH]&=(~masc_CoilH); //METTO ZERO DOVE NON SCRIVO
	//	BuffTX[42]&=(masc_CoilH);//metto zero dove scrivero
	//	BuffTX[42]|=BuffRX[CrcH];
	  //  }
}
	

	BuffTX[2]=0;//register add high   
	BuffTX[3]=BuffRX[3];//register add high   
	BuffTX[4]=0;//n.ro registri low   
	BuffTX[5]=BuffRX[5];//n.ro registri high   

	Valore2=5;
	Valore1=5;
	LungBuffTX=6;

	WrtL=BuffRX[3]; //241101
	WrtH=WrtL+BuffRX[5]-1 ;     //241101
	WrtCmdEE=1;     //241101 comando di scrittura


/*
#else ifdef dat4148 

        Valore2=BuffRX[5]*2; //n.ro registri 250102
Indice=Indice-Valore2;
if (Indice!=9)  return 7;//250102 solo 2 byte dopo


	BuffTX[1]=0x10;          // tipo comando


if (BuffRX[2]!=0)  return 2; //start address tra 0  e 255
if (BuffRX[4]!=0)  return 2; //punti tra 1 e 16

#define Max16 21  //011107 indirizzo massimo e minimo che mi puo chiedere
#define Min16 0
CrcL=BuffRX[3]; 			//indirizzo minimo richiesto
CrcH=BuffRX[3]+BuffRX[5]-1; //indirizzo Massimo richiesto


if(!ContrAdd (0x10,BuffRX[3],BuffRX[3]+BuffRX[5]-1) )//240316
return 2;//240316


if (CrcH<Min16)	 return 2; //fuori dal range
if (CrcL >Max16)   return 2;

if (CrcL<=Min) 	CrcL=Min; //range minore
if (CrcH>=Max)	CrcH=Max;

        Valore1=3+CrcL; //offset 3+0
        Valore1=Valore1*2;   //START ADDRESS 3*2=6 come n.ro byte da scrivere

		Valore2=(CrcH-CrcL+1)*2; //n.ro registri da scrivere

BuffTX[3]=CrcL;

	WrtL=CrcL; //Indirizzo minimo scritto
	WrtH=CrcH; //indirizzo massimo scritto




for (I2=0;I2<Valore2;I2++){  //211201 fatto byte a byte 
	     //!!!Attenzione ritardo 1.24 mSec a 2.5Mega	
     //togliere in a42bis questo delay oppure fare trasferimento byte
     // fuori dall'interrup 
	CrcL=Valore1+I2;//indice BuffTX
	CrcH=7+I2;//indice BuffRX

 
        if (!((CrcL>=8&&CrcL<=11)||(CrcL>=26&&CrcL<=27))){//050502
	//	BuffTX[CrcL]|=BuffRX[CrcH];  //valore data LOW 		
                 BuffTX[CrcL]=BuffRX[CrcH];  //valore data LOW 

	}
}
	

	BuffTX[2]=0;//register add high   
	//BuffTX[3]=BuffRX[3];//register add high   
	BuffTX[4]=0;//n.ro registri low   
	//BuffTX[5]=BuffRX[5];//n.ro registri high   
//230416	BuffTX[5]=Valore2;//n.ro registri scritti  
	BuffTX[5]=BuffRX[5];//n.ro registri scritti 

	Valore2=5;
	Valore1=5;
	LungBuffTX=6;

	//WrtL=BuffRX[3]; //241101
	//WrtH=WrtL+BuffRX[5]-1 ;     //241101
	WrtCmdEE=1;     //241101 comando di scrittura

#endif
*/
return 0;
}

//*******************************0x10
unsigned char Case0102(void){
BYTE i; //,Valore11;

if (Indice!=8) return 7;//250102 solo 2 byte dopo

//	LocalBuffer[0]=AAL_;//151201 BuffRX[0];    //address
	LocalBuffer[1]=BuffRX[1];    // tipo comando


if (BuffRX[4]!=0) return 2; //fino a 256 coils
if (BuffRX[5]>32)return 2; //limitato a 32 ma puo fare di piu massimo 16+16 colis


		Indirizzo.IndChr[0]=BuffRX[3];
		Indirizzo.IndChr[1]=BuffRX[2];
	
 

//		if (  (Indirizzo.Indir+BuffRX[5]) > (MaxReg *16)  ) return 2;	

#if defined  dat4188 || defined dat4130
		if (  (Indirizzo.Indir+BuffRX[5]) > ((MaxReg-9) *16)  ) return 2;	//parte dal 9nono registro
#endif
#ifdef dat4148
		if (  (Indirizzo.Indir+BuffRX[5]) > ((MaxReg-9) *16)  ) return 2;	//parte dal 9nono registro
#endif


	//	NroRegistro=Indirizzo.Indir/16; 				//222
	//	NroBitI=(BYTE)Indirizzo.Indir-NroRegistro*16;    //3

//NroRegistro=Indirizzo.Indir/16; 
NroRegistro=Indirizzo.Indir/8/2; //20092021							
NroBitI=(unsigned char)Indirizzo.Indir-NroRegistro*16;    //
//NroRegistro=NroRegistro+11; //+ offset i coils partono da registroF[12] //080517
//NroRegistro=NroRegistro+12; //+ offset i coils partono da registroF[12]
#ifdef dat4148
NroRegistro=NroRegistro+12; //4148
#else
NroRegistro=NroRegistro+11; //4188 4130
#endif

//Ricalcolo N.ro byte da trasmettere
	Tempor=BuffRX[5]/8; 
	if( (BuffRX[5]-Tempor*8)>0)Tempor++; // mi serve dopo perche sporco BuffRX[5]
//*******

Ind=3;
LocalBuffer[2]=1;


Tempor1= BuffRX[5]/16;//nro di coils a gruppi di 16
Tempor2=BuffRX[5]-Tempor1*16; // ultimo coils che rimangono  da 1 a 16


//++++++++++++++
//Valore11=BuffRX[5]; //mi serve dopo
Valore1=BuffRX[5]; //mi serve dopo
for (i=0; i<16; i++){  // massimo 16+16 colis

	if (Tempor1==0){ //  coils sono meno di 16
				BuffRX[5]=Tempor2; i=16; // fai l'ultimo giro
				if (BuffRX[5]==0) goto f2; //16 coils esatti o multipli di 16
				}
	else{ 
		Tempor1--;
		BuffRX[5]=16;
		}
//+++++++++++++++++++

			ShiftCoil=0b000000000001;
			NroBit=NroBitI;
		
				Registro=0;
		
		
			for (bits=0;bits<BuffRX[5];bits++){

				 if (NroBit<8/*9*/){ //tra1 e 8
				Shift=0b0000000000000001;
				Shift=Shift<<(NroBit/*-1*/);
				CoilScrivere=registroF[NroRegistro];
					if (CoilScrivere&Shift)Registro|=ShiftCoil;
					else Registro&=(~ShiftCoil);								
					}
		
				else if (NroBit<16/*17*/){ //tra 9 e 16
				Shift=0b0000000100000000;
				Shift=Shift<<(NroBit-8/*-1*/);
				CoilScrivere=registroF[NroRegistro];	
					if (CoilScrivere&Shift)
									Registro|=ShiftCoil;
					else Registro&=(~ShiftCoil);							
				}
		
				else if (NroBit<24/*26*/){ //tra 17 e 25
				Shift=0b0000000000000001;
				Shift=Shift<<(NroBit-16/*-1*/);
				CoilScrivere=registroF[NroRegistro+1];
					if (CoilScrivere&Shift)
									Registro|=ShiftCoil;
					else Registro&=(~ShiftCoil);
				}
		
				else if (NroBit<32/*35*/){ //tra 26 e 34
				Shift=0b0000000100000000;
				Shift=Shift<<(NroBit-24/*-1*/);
				CoilScrivere=registroF[NroRegistro+1];
					if (CoilScrivere&Shift)
									Registro|=ShiftCoil;
					else Registro&=(~ShiftCoil);									
				}
		
			NroBit++;
				if(bits!=0)
					if( (bits/8)*8==bits )
						{Ind++;LocalBuffer[2]++; //ogni 8 giri cambia Indice byte
						}
				ShiftCoil=ShiftCoil<<1;  
			}	//fine bits
		
			if((LocalBuffer[2]/2)*2==LocalBuffer[2]){ // se pari
				LocalBuffer[Ind]=Registro/256;	LocalBuffer[Ind-1]=(BYTE)Registro;
				Ind++;LocalBuffer[2]++;
				}
			else
				LocalBuffer[Ind]=(BYTE)Registro;
		
		NroRegistro++;
		
} //fine i

f2:
//Ricalcolo N.ro byte da trasmettere
	LocalBuffer[2]=Tempor; 
	





	if(Valore1<=8){  //da 0 a 8 coils
	BuffTX[2]=1;
	LungBuffTX=4;
	} //numero di byte
	else if( (Valore1>=9) &&(Valore1<=16) ) //da 9 a 16 coils
	 {BuffTX[2]=2;
	LungBuffTX=5;
	} //numero di byte
	else if( (Valore1>=17) &&(Valore1<=24) ) //da 17 a 24 coils
	 {BuffTX[2]=3;
	LungBuffTX=6;
	} //numero di byte

	else if( (Valore1>=25) &&(Valore1<=32) ) //da 25 a 32 coils
	 {BuffTX[2]=4;
	LungBuffTX=7;
	} //numero di byte



//*******

	Valore1=4;//Valore1 e Valore2 devono avere un valore uguale altrimenti in AAA1
	Valore2=4; // si saltano Bytes di Trasmissione

//*******
return 0;
}
//**************************0102******

unsigned char Case05(void){


if (Indice!=8) return 7;//250102 solo 2 byte dopo
//	BuffTX[0]=AAL;//151200 BuffRX[0];    //address
	BuffTX[1]=5;            // tipo comando

if (BuffRX[2]!=0) return 2; //start address 


if(!ContrAdd (0x05,BuffRX[3],BuffRX[3]))//240316
return 2;//240316


/* gia controllato con ContAddr()
#if defined  dat4188 
//if(!((BuffRX[3]>=4)&(BuffRX[3]<=35)))  return 2;//080806 da 4 a 35 posso scrivere 010706
if(!((BuffRX[3]>=16)&(BuffRX[3]<=95)))  return 2;//290316
#endif

#if defined   dat4130
if(!((BuffRX[3]>=4)&(BuffRX[3]<=34)))  return 2;//290316
#endif

# if defined  dat4148
if(((BuffRX[3]>=16)&(BuffRX[3]<=27))) return 2;//050502 da 17 a 28 non scrivo
#endif
*/

if (!((BuffRX[4]==0)|(BuffRX[4]==0xFF))) return 2; //o 0 o FF 
if (BuffRX[5]!=0) return 2; //

I2=BuffRX[3]/8; //3
//BuffRX[3]=BuffRX[3]-I2*8; //2
#if defined dat4188 || defined dat4130
LungBuffTX=I2+22; //serve dopo era 6
#else //ifdef dat4188
LungBuffTX=I2+24; //serve dopo era 6
#endif
//10202

Valore2=BuffRX[3];//-1;
Valore1=1;
for (I2=0;I2<(Valore2&0b00000111);I2++){
Valore1=Valore1<<1;
}

 
	if(BuffRX[4]==0){ Valore1=~Valore1;
	BuffTX[LungBuffTX]=BuffTX[LungBuffTX]&(Valore1);
	}
	else BuffTX[LungBuffTX]=BuffTX[LungBuffTX]|(Valore1);
	
//----------------------
	



	BuffTX[2]=0;
	BuffTX[3]=BuffRX[3];
	BuffTX[4]=BuffRX[4];
	BuffTX[5]=0;
	LungBuffTX=6;
	Valore1=5;//201001
	Valore2=5;









return 0;
}
//*****************05***************

unsigned char Case0F(void){

//*******
if (BuffRX[6]==0) return 7;
Indice=Indice-BuffRX[6];//
if (Indice!=9) return 7;//
if (BuffRX[4]!=0)return 2; //fino a 256 coils
if (BuffRX[5]>64)return 2; //limitato a 64 ma puo fare di piu


	//BuffTX[0]=AAL_;//151200 BuffRX[0];    //address
	BuffTX[1]=0x0F;         // tipo comando


		Indirizzo.IndChr[0]=BuffRX[3];
		Indirizzo.IndChr[1]=BuffRX[2];


	
		if ( ( (Indirizzo.Indir+BuffRX[5]) > (MaxReg)*16)  ) return 2;	//512*16=8192


//NroRegistro=Indirizzo.Indir/16;
//NroBitI=(unsigned char)Indirizzo.Indir-NroRegistro*16;    //3

//NroRegistro=Indirizzo.Indir/16; 
NroRegistro=Indirizzo.Indir/8/2;	//20092021						
NroBitI=(unsigned char)Indirizzo.Indir-NroRegistro*16;    //
NroRegistro=NroRegistro+11; //+ offset i coils partono da registroF[12]

if(!ContrAdd (0x0f,Indirizzo.Indir,Indirizzo.Indir+BuffRX[5]-1))//240316
return 2;//240316


Ind=7;

if ((BuffRX[6]-(BuffRX[6]/2)*2 )==1 ) BuffRX[6]+=1; //se dispari portalo a pari -=2 fa casini

for (;BuffRX[6]>=1;BuffRX[6]-=2){

	CoilScrivere=BuffRX[Ind]+256*BuffRX[Ind+1];
	ShiftCoil=0b000000000001;
	NroBit=NroBitI;

	for (bits=0;bits<BuffRX[5];bits++){

 if (NroBit<8/*9*/){ //tra1 e 8
		Shift=0b0000000000000001;
		Shift=Shift<<(NroBit/*-1*/);
			Registro=registroF[NroRegistro/*+1*/];
			if (CoilScrivere&ShiftCoil)Registro|=Shift;
			else Registro&=(~Shift);								
			registroF[NroRegistro/*+1*/]=Registro;
			}
		else if (NroBit<16/*17*/){ //tra 9 e 16
		Shift=0b0000000100000000;
		Shift=Shift<<(NroBit-8/*-1*/);	
			if (CoilScrivere&ShiftCoil)
							registroF[NroRegistro/*+1*/]|=Shift;
			else registroF[NroRegistro/*+1*/]&=(~Shift);								
		}
		else if (NroBit<24/*26*/){ //tra 17 e 25
		Shift=0b0000000000000001;
		Shift=Shift<<(NroBit-16/*-1*/);
			if (CoilScrivere&ShiftCoil)registroF[NroRegistro+1/*+2*/]|=Shift;
			else registroF[NroRegistro+1/*+2*/]&=(~Shift);									
		}
		else if (NroBit<32/*35*/){ //tra 26 e 34
		Shift=0b0000000100000000;
		Shift=Shift<<(NroBit-24/*-1*/);
			if (CoilScrivere&ShiftCoil)registroF[NroRegistro+1/*+2*/]|=Shift;
			else registroF[NroRegistro+1/*+2*/]&=(~Shift);									
		}
	NroBit++;
	ShiftCoil=ShiftCoil<<1;  
	}	
NroRegistro++;Ind=Ind+2;//BuffRX[5]-=16;//230316
}

	BuffTX[2]=BuffRX[2];
	BuffTX[3]=BuffRX[3];
	BuffTX[4]=BuffRX[4];
	BuffTX[5]=BuffRX[5];

	LungBuffTX=6;
	Valore1=5;//201001
	Valore2=5;
return 0;
//*********
}
//***************************0x0F*******

//150714  081015

unsigned char parRTU(void)//051017
{

   // Odd=0;Even=0;Space=1;Mark=0;  space = Start Mark =Stop
if(Rtu==0) //se ASCII va solo in 8 bit 
		return 0;
	if(Space==1)
			 //TX9D=0;
			TX9D=1;
  //  else if(Mark==1) 
	//		TX9D=1;
    else{
    //PARITY(I2)   ;
	parita(AA0)
      if((AA0&0b00000001)){
	      if (Even==1) TX9D=1;
	      else if (Odd==1) TX9D=0;
      }else {
			if(Odd==1)TX9D=1;
			else TX9D=0;
	  }
	}

return 0;
}

//******comando 0x17 //290818
unsigned char Case23(void){

//  fai prima come case304

	//BuffTX[0]=AAL_;//    //address
	BuffTX[1]=BuffRX[1];    // tipo comando

if (Indice!=( 13 + BuffRX[10]) )
					 return 7;//250102  //
//controllo ed esecuzione come comando 04  *******************************
#if defined dat4188 || defined dat4130

//controllo lettura
if (BuffRX[2]!=0)  return 2; //start address tra 0  e 255
if (BuffRX[4]!=0)  return 2; //punti tra 1 e 16
if(!((BuffRX[5]>=1)&(BuffRX[5]<=MaxReg))) return 2;//9 N.ro punti 20<----220906
Valore1=BuffRX[3]+BuffRX[5];//5
//	if((BuffRX[3]>=0)&(BuffRX[3]<=29)){//13 start tra 0 e 29
	if((BuffRX[3]>=0)&(BuffRX[3]<=MaxReg-1)){//13 start tra 0 e 37 220906
	//	if (Valore1>30) BuffRX[5]=30-BuffRX[3];
		if (Valore1>MaxReg) BuffRX[5]=MaxReg-BuffRX[3]; //220906
	}  /*else if((BuffRX[3]>=80)&(BuffRX[3]<=87)){//13 start tra 81 e 88
		if (Valore1>=88) BuffRX[5]=88-BuffRX[3];
		BuffRX[3]-=64;//scalo da 80 a 16
	
	} */else   return 2;
// controllo lettura

//scrittura 0x10
if (BuffRX[6]!=0)  return 2; //start address tra 0  e 255
if (BuffRX[8]!=0)  return 2; //start address tra 0  e 255
if(!ContrAdd (0x10,BuffRX[7],(BuffRX[7]+BuffRX[9]-1)) )//240316
return 2;//240316
// scrittura 0x10



	BuffTX[2]=BuffRX[5]*2; //n.ro byte count massimo 32

	Valore1=3;//201001
       Valore2=2*BuffRX[3]+Valore1+3;//201001   offset
	
	LungBuffTX=Valore2+BuffRX[5]*2;  //    //11    5
/*
#else ifdef 4148
	BuffTX[1]=BuffRX[1];    // tipo comando

if (Indice!=8) return 7;//250102

if (BuffRX[2]!=0) return 2; //start address tra 0  e 255
if (BuffRX[4]!=0) return 2; //punti tra 1 e 16

#define Max 21  //011107 indirizzo massimo e minimo che mi puo chiedere
#define Min 0
CrcL=BuffRX[3]; 			//indirizzo minimo richiesto
CrcH=BuffRX[3]+BuffRX[5]-1; //indirizzo Massimo richiesto

if (CrcH<Min)	return 2; //fuori dal range
if (CrcL >Max)   return 2;

if (CrcL<=Min) 	CrcL=Min; //range minore
if (CrcH>=Max)	CrcH=Max;




	WrtL=CrcL; //Indirizzo minimo letto
	WrtH=CrcH; //indirizzo massimo letto
WrtLL=1; //e' stato letto registro  230216

	BuffTX[2]=(CrcH-CrcL+1)*2; //n.ro byte da trasmettere
	

	Valore1=3;//201001

        Valore2=2*CrcL+Valore1+3;//201001   offset
	

	LungBuffTX=Valore2+BuffTX[2];  //    //11    5
*/
#endif

// come case10 scrivi bytes



/*
valore2=BuffRX[5]*2; //n.ro registri 250102
        Valore1=3+BuffRX[3]; //offset 3+0
        Valore1=Valore1*2;   //START ADDRESS 3*2=6


for (I2=0;I2<Valore2;I2++){  //211201 fatto byte a byte 

	CrcL=Valore1+I2;//indice BuffTX
	CrcH=7+I2;//indice BuffRX

		BuffTX[CrcL]=BuffRX[CrcH];  //scrivo registri
	      

}

*/



BYTE Valore11,Valore22;

Valore22=BuffRX[9]*2; //n.ro registri 250102
        Valore11=3+BuffRX[7]; //offset 3+0
        Valore11=Valore11*2;   //START ADDRESS 3*2=6

for (I2=0;I2<Valore22;I2++){  //211201 fatto byte a byte 

	CrcL=Valore11+I2;//indice BuffTX
	CrcH=11+I2;//indice BuffRX

		
		BuffTX[CrcL]=BuffRX[CrcH];  //scrivo registri
	       

}
	
	//WrtL=BuffRX[7]; //241101
	//WrtH=WrtL+BuffRX[9]-1 ;     //241101
	//WrtCmdEE=1;     //non lo fa per EEprom  comando di scrittura

//*****


return 0;
}

//****290818****************

//**150714

/*
BYTE ContrAdd (BYTE Comm,int Min ,int Max)
{

//if(Debuga==1)
//	return 1;

//#if defined DAT8130 && !defined DAT8188 && !defined DAT8148 && !defined DAT8024 //8130

	const    WORD  Add[] = 
	{
	3,4,6,10,11,12,30,32,33,38,39,40,41,42,43,44,45 
	};


	 const  WORD  Add1[] = 
	{
	16,17,18,19,20,21,22,23,23,
	32,33,34,
	80,81,82,83,84,85,86,87,
	88,89,90,91,92,93,94,95	
	};
//#endif //8130

#if defined DAT8188 && defined DAT8130 && !defined DAT8148 && !defined DAT8024 //8188

	 const  WORD  Add[] = //Registri
	{
	3,4,6,10,11,12,30,32,33,38,39,40,41,42,43,44,45 
	};


	 const  WORD  Add1[] = //Coils
	{
	160,161,162,
	488,489,490,491,492,493,494,495,
	520,521,522,523,524,525,526,527,
	536,537,538,539,540,541,542,543 
	};
#endif //

#if defined DAT8148 && defined DAT8130 && defined DAT8188 && !defined DAT8024//8148

	 const  WORD  Add[] = 
	{
	3,4,6,10,12,32,33,38,39,40,41,42,43,44,45 
	};


	 const  WORD  Add1[] = 
	{
	160,161,162,
	488,489,490,491,
	520,521,522,523,524,525,526,527,
	536,537,538,539,540,541,542,543 
	};
#endif //

#if defined DAT8130 && defined DAT8024 //8024

	 const  WORD  Add[] = 
	{
	3,4,6,10,12,30,31,40,41,42,43,48,49,50,51,56,57,58,59 
	};


	 const  WORD  Add1[] = 
	{
	160,161,162
	};
#endif //

BYTE A;
int  Y,I;
//*************

WORD* p;
if (Comm==6 || Comm==0x10 ) //comando6 e 0x10  dat3130 R/W
	p=Add;
if (Comm==5 || Comm==0x0f ) //comando6 e 0x10  dat3130 R/W
	p=Add1;

//Y=*(p+4);

for(Y=Min;Y<=Max;Y++)
	{
		
	//I=sizeof(Add1)/sizeof(WORD);
		A=0;
		for (I=0;I<sizeof(Add1)/sizeof(WORD);I++)
		{
		 	if(Y==*(p+I)){ 
				A=1; //c'e'
				
			}
		}
		if(A==0) 
			return 0;//non c'e'
	}

return 1;
}
*/