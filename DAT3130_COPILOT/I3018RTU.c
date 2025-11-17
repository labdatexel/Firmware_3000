#include "valori1.h";  //definizione AA,TT,idem a valori2.h per extern

//#include "stdio.h";
#define  ContrHex(a) if ( !(((a>='0')&(a<='9'))|((a>='A')&(a<='F'))) ) goto nonVal //pedro
#define  ContrDec(a) if ( !((a>='0')&(a<='9')) ) goto nonVal //pedro
#define  ContrASC1(a,b,c) if ( !((a>=b)&(a<=c)) ) goto nonVal //controllo tra due valori
#define  GIEs0 do{GIE=0;}while(GIE==1); //150302
#define parita(a) a=(a>>4)^a;a=a^(a>>2);a=a^(a>>1);//calcolo parita

//         260906  circa 60 cicli invece di 100 120 di quello originale
#define Crc16(Crc)  	\
Crc>>=1;if (Carry) Crc^=0xA001;\
Crc>>=1;if (Carry) Crc^=0xA001;\
Crc>>=1;if (Carry) Crc^=0xA001;\
Crc>>=1;if (Carry) Crc^=0xA001;\
Crc>>=1;if (Carry) Crc^=0xA001;\
Crc>>=1;if (Carry) Crc^=0xA001;\
Crc>>=1;if (Carry) Crc^=0xA001;\
Crc>>=1;if (Carry) Crc^=0xA001;

char flagSielco=0;//12102021

#define SSPBUF_ SSPBUF   //150312
//#define   SSPBUF_ GIEs0 \
//		    	  SSPBUF   

//		nuovo con pic16c63 parto da 4081 byte il 21/07/00
//              dopo ferie con curve vecchie 4360 byte 
//		76 78 21 bank0,1,2

/*     parto dal i700n.c il 24/12/00 per otto input analogigici
// 200101 modifiche dal i7018.c del salvataggio del 200101 in poi

// nuovo stampato
// 140301 cheksum anche per #10
// 150301 interrup non desiderarti
// 230301 val_fissi e,(tipo_com e wrti enable in EEram.c),init
// 240301 corretto tutto curve24.h
// 250301 corretto ter_e,tolto pt100,ni100,COSTK2,zero,span,progsystem
//        agg_eram da 0 a 21 (22)
// 030401 interrup piu veloce in rx
// 040401 aggiorno il systema dopo aver ricuto %AA..
// 120k con 470k 0.796610 050401 partitore temp
// 060401 sistemato %AA
// 070401 20.000 ma
// 140401 Npunti=26 i punti sono 27 ma indice va da 0 a 26
// 200401 Comando $AABx  97 byte
// 240401 tolti i blank in #AA ed in hex fare chksum diverso
// 290401 comando RTS comline 	24 byte
// 290401a led che blinkera
// 030501 se tutti disabilitati non si inchioda
// 050501 Cimp e' ritardato per andare a 38.4 con opto lento
// 050501a se ci sono dentro blank riduco il ritardo in TX con I1++
// 050501b comando $AA5 Bits implementato
// 110501 implementato comando #** e $AA4 syncronismo
// 130501 si puo tarare anche con tutti i canali disabilitati tranne lo zero
// 150501 SE COMANDO CON RISPOSTA AA? resettava tipo_com per cui dopo non
//	  aggiornava es $AA5xx vedi progr. 7000util per 7018	
// 250501 bUFFERrX corto per cheksum e poi sporcava EEram[] se messaggio
//        > 14 byte
//        tolti tipo_com=230,224,223,221,218 che non erano gestiti e bloccava
//        aggiornamento EEram[] dalla EEprom
// 020402 watchdog
//	160402 sistemato Cjc dopo 70 gradi
//      180502 Quarzo per AD a 4915200
//             default per F_mis .F_mis prende solo i valori consentiti 
//      190502 500.0 mV trasformato in 320 mV taratura(0. 250mV)
// 200502 sistemato Val_fissi    
// 030602 Flagtx messo dopo GIEs0 ecc 
// 260902 la partenza misura setta e dopo resetta FSYNC cambio versione

//   180403 versione 3300 ******************
//180403 aumentato indiceTx<= altrimenti in Ascii 30 byte non trsmette Cheksum
//       Wdt ha solo un valore di eeprom

//***************************vers 33xx
//  150306 Variazione per versione 33xx dove ogni input puo essere programmato
//         purche l'a/d abbia lo stesso guadagno
//********
//  010406 Ogni canale ha la sua taratura
//  scrivere Address 0 21...22....28 Zero
//  scrivere Address 0 31...32....38 Span
//  Ogni canale puo essere mV Term ecc purche il guadagno dell'AD non vari

//  140506 messa taratura per ogni amlificazione
	K2:K1 Pos0  (50 mv) 56 57 58  59 60 61   TipoAmpl=0
	................		
	K2:K1 Pos7  (50 mv) 98              73	


	K2:K1 Pos0  (100 mv) 74 75 76  77 78 79  TipoAmpli=8
	................		
	K2:K1 Pos7  (100 mv) 146             151
		
  ecc. ecc		ecc   ecc



	K2:K1 Pos0  (20mA)   170              175  TipoAmpli=32
	................		
	K2:K1 Pos7  (20mA)   242             247


//	160506 la taratura costk2() e' unica per ogni guadagno
//             in Ma e 10 V o 1V varia kosteng per ogni input 

//  180506 ottimizzata taratura partito da mavolt del 140506 


//  190506 115200 kbs con 7.3728 Mega
    aggiunto in EEram nop per andare in lettura EEram con quarzo alto

// 060506 variazioni per 115200 quarzo 7372800
//  !!! importante fare i(SPBRG!= xx ) SPBRG=xx altrimenti non va bene
//      con 7.37 mhz a 1200 e 2400


//220906  variazione per avere offsetmisura per ogni misura vedi tabella

// 260906 cambiato Crc perche troppo lento a 115200 non va bene

// 011006 quelli  non abilitati vengono messi a zero 

// 041006 allungato tempo scrittura eeram da 350 a 750 non era fatto

//250607 10V  e 20 mA lo fa con (0x04) con 250 mV partitore 1 a 100  e res < 15 Ohm

//**********per la versione finale
// compilare in debugger 
//passare a programmer senza compilare 
// programmare

//121011 piclf1938
//161011 idem 
//181011 idem

//191011 registri per uscita ingenerizzata
//161111 versione 3404 dopo desana 3403 

//251111 msistemato delay piu corto=0 
//  uguale a 4 caratteri 

261111 phase loc 4x quarzo a 29491200

//150714 messa parita anche in RTU
//la funzione parita va messa come call e in quel modo barbaro altrimenti
//il linker da errori

//081015 nuova versione barra Din basso
//210116 messo su dat4188 latch su e giu in 40014
//230216 corretto scrittura 6 e 0x10 solo per MaxReg da scrivere
//230216 sistemato 57600 bps era errato
//230216 sistemato cont0 ex 10k sia in reset che nella conta non usa TMR1 DAT4148
//040316 corretta parita in ASCII 
// fa ASCII 7bit +parita
// RTU 8 bit con e senza  parita
// in RX non controllo se il 9 bit e' Ok o no
// in TX e' corretto
//delay fotoc lento allungato
//210316 versione 5201
// !!attenzione il I3018_rtu.c e' diverso da quello del dat3130 e dat3148
//uso 
 ../Dat3188_1938/I3018rtu.c
 ../Dat3188_1938/comuni.c
 ../Dat3188_1938/comuni2.c
 ../Dat3188_1938/EEramFlash.c
 ../Dat3188_1938/interrup.c

 ../Dat3188_1938/valori1.c
 ../Dat3188_1938/valor2.c

//200616 csele modificati . In letturs mancavano 
//210616 reset sui MCP23S18
//010716 Led TX in ASCII non funzionava
//210716 errore AAL con AAL_ aggiornato da EEprom
//   CCL ha lostesso errore ma viene corretto subito dopo nel software

//080517 Errore in comando 01 02


//*******************************************
vengono usate le strutture per le termocoppie
si usa un solo puntatore alla struttura 2 bytes pero
tutte le curve devono essere uguali 128 bytes circa
per cui occupa piu ROM
****************************************************/


// Parto col DAT318RTU il 15/03/02 dalla versione I7018 C001 //150302
// rom 6088 bank0 88 bank1 67 bamk2 59 bank3 60
// 280302  Abil misure lo metto in ram BuffTX[65] anzicche in eeram
// 290302 tolto masc_coil ed aggiornato indice BuffTX[24,25] per coil

//030217 Espansione con chip selet separati
//funziona solo al power up 
// con lo stampato nuovo della espansione e' necessario
// controllare i due chip select


//parto dalla serie 10xxx
//090917 tolta portE e portD
//140917 tolto Dpsw

//250917 fa tutti e tre i dat8188 30 4 48
// parto da chksum fd50
// fatto solo TRIS e porte 
// WDT divide per 4

//051017 due stop bit in RTU (era errato)

//290818 messo comando 0x17 solo per dat3188 
//in scrittura scrive non scrive in EEprom 
//WrtcmdEE =0;


//090620 cambiata definizione porte di uscita relè perchè era invertita
//Derivato dal serve dat3130comando23 BBB0

//11062020 Identificativo in EEprom messo da 0x68 a 0x71 poiche sul dat3018P e' tutto occupato

//10062021 sistemato errori fatti alla veloc di 19200

//20092021 
//NroRegistro=Indirizzo.Indir/16; va cambiato in
//NroRegistro=Indirizzo.Indir/8/2;
// prodotto di struttura per variabile crea macro sbagliata
// da provare tutti i /16 
//in funzione del banco deifattori

//12102021 modificato nome SSxH per rtu none (sia Horner  che Sielco)

//17032022 messo ritardo Cimp=0 fine TX
//18032022 sistemato corto circuito uscite  0 24V
//31032022 corretto indice buffrx if(Indice>=26)//10 //31032022



//extern unsigned char bank1 EEram[10]; //8+66+3+3+3

extern void Read_Output(unsigned char Addr,unsigned char bcount,unsigned char *data);

extern Read_Seq(unsigned char Addr,unsigned char bcount,unsigned char indice);
extern void WrtEE(unsigned char Addr,unsigned char TxByte);
extern Prog();  
extern unsigned int Trasf1(unsigned char A1, unsigned char A2);
void AggPorte();
//extern float *Trasf2(unsigned char I);NON USATA 200101 
//extern unsigned char RXCHAR();NON USATA 200101
//extern void Putchar(unsigned char Tx_car);200101
extern Sprtf(float *In,char virg,char *pOut);
extern Atof(float *In,char *pOut);
extern AtofH(float *In,char *pOut); //come atof ma per esadecimale
extern char  AscInt (char *S);  //conversione da ascii a intero
//*********************************
//Wrt_seq(17,3,19) scrive in eeram 17,18,19 EEram[19],EEram[20],EEram[21]
//************
extern Wrt_Seq(unsigned char Addr,unsigned char bcount,unsigned char indice);
//****************************************
#define BYTE unsigned char //081015
extern void ScriviUscita(BYTE A, BYTE B); //081015
unsigned int  LeggiInput(BYTE Chip);//081015
unsigned  int Dpsw; //081015
extern unsigned int  LeggiInput(BYTE Chip);//081015
bit DpsWOn=0;//081015
BYTE AAL_;
BYTE CCL_;
bit Taratura=0; //190917 11062020

extern bit Reset_;//230616
void ReadEEram(void);
void ResChip(void);

void TX_ONE(void);
void WAIT_4(void);
void V_READY(void);
void MISAD77(void);
void DETECT(void);
//void CRLF(void);
void NORMAL(void);
void TERMO(void);
void ProgSystem(void);
float *Trasf(float *B,float *C); //105 byte di vantaggio su 4 chiamate
//calcola la kostante che serve a calcolare K2)
float costK2(void);
void incr(void); //7018
void VAL_FISSI(void);  //230301
void VediMisura(void);//150306
char Trasf3(char In);  //150306
void AggBuffer(void); //011006



char  *pOut,comando;
//char  InOld;//		

char N,N1;  //aggiornamento EEram 			
unsigned char Cont1;  //timeout comandi
unsigned char Cont2;  //watch dog timer contatore
unsigned int Cont3;    //watch dog timer 081015
			
#ifdef dat4148
unsigned char TempL,TempH,TempL1,TempH1; //181109
#define Cont(a) BuffTX[(a+35)]++; \
if (BuffTX[a+35]==0) BuffTX[34+a]++;
//char  ByteInOld,ByteInHOld; //~ByteIn in bank1 non va bene   011104
#endif

char Indice,I1,I2;//bufferRxe buffTX col suo indice e puntatore
//char Tipo_Com;  //tipo di comando es: 219 come da paragrafo 2.19
#define Tipo_Com BuffTX[7] //030102

# define F_MIS F_MIS_P //150306
char F_MIS_P; //150306
char IndEEram;	//150306
char TipoAmpli; //140506

const struct  Ter *punt ;//puntatore a Ter 
//const struct  Ter1 *punt1 @ 0x70 ;//puntatore a Ter 
//bank2 char  *PuntBuff; //puntatore ai buffer della struttura 
			//delle 8 misure sita nel bank2 7018

unsigned char GCHA;  // GCHA globale 7018     
unsigned int delay; //ritardo da 0 a 255  7018
char CntMis,Posizione;         //cont misure 0,7  7018
//char jolly;    //serve in cheksum 140301

//**150302
//char bank1  BuffRX[41];//1 to 16 byte alla volta in scrittura
char bank1  BuffRX[27];//1 to 8  byte alla volta in scrittura 220906
//********************

unsigned int Timer1; //200616
unsigned int Timer2; //200616
unsigned char DelayDpsw; //200616
unsigned int DpswOld;//200616


bit  FLAG04 ; 
bit  FLAG10;
bit  RxBit;
bit  FLAG11;
bit Neg;
bit Trovato;
//bit F_PR_PROC;		//=1 SE DEVO FARE PR_PROC
bit FLAG00;
//bit FLAG06;   non usato
//bit Ricerca;	//flag ricerca comando 
bit Flag1;     //flag serve a Fifo TX

bit TimeoutWdt; //time out wdtdog 
bit chekS; //bit cheksum anable
bit Breaq;	//Breaq out input
//bit SynData;	//prima volta sync data 110501
//bit Syn;        //trasmetti syn dati 110501
bit Lineare;    //se la misura e' lineare +- 50 mv +-20 mA ecc
//bit BitS;	//vedi comando 25 050501b
bit Init;       // 
//bit TutteTX;    //7018 tutte le misure
bit lampbit;    //290401a
bit FlagLamp;   //290401a
bit porta1b;    //180506
bit PrimaVolta;//251111

#ifdef dat4148
bit WrtLL; //140507b lettura 40009
bit Risposta; //011107
#endif

//150302
bit Ricerca; //=1 durante messaggio per RTU
bit RicercaA;//per ASCII =0 se ricerco ';'
bit Rtu; //RTU o ASCII
bit Primo;
bit Cr;//ricevuto Cr
bit Delay; //delay ritardo tra rx e tx

bit FlagTX;     //291001 dice se stiamo trasmettendo bytes
bit WrtCmdEE;   //comando di scrittura 
bit Even;	//parita 110102
bit Odd;	//parita 110102
bit Mark;	//parita 110102
bit Space;	//parita 110102
bit NoveBit;	//e' il 7/8 bit 150714 se 1=9 bit else 0= 8bit 081015


//# define masc_CoilH 0b11001100 // dove c'e 1 non scrive 290302

struct tipostr  //struttura del Crc
{
unsigned char Crc_L;  //191011
unsigned char Crc_H;
};


union tipo
{
struct tipostr Crc_X;
unsigned int Crc0; //e' unsigned perche rrf o rlf sono come /2 o *2
		   // entra sempre lo zero e non il segno	
}Crc1;

# define CrcL Crc1.Crc_X.Crc_L  
# define CrcH Crc1.Crc_X.Crc_H  
# define Crc  Crc1.Crc0    

//**********CRC

union tipo2
{
struct tipostr Valor;
unsigned int Valore;
}struA;

# define Valore1 struA.Valor.Crc_L  
# define Valore2 struA.Valor.Crc_H  
# define Valore  struA.Valore  
//*******

char  Val;	//210102
char contSpace;//serve a trovare lo space
char cheksum;
char LungBuffTX;
char bank1 WrtL,WrtH;  //241101 indice alto e basso per wrt in eeram
unsigned char IndiceTX;//191011
unsigned char t4,t4a;//081015
unsigned int TimerStatus; //081015
unsigned char  ByteIn;//081015
#if defined dat4148 || defined dat4130
unsigned char  ByteInH;//081015
#endif
char ValH; //190506
//081015unsigned char Ntemp,NtempM; //220906 191011
//081015char PosizNull;//011006

//float In,InOld,OutH,OutL;//191011
BYTE InOld;//081015

#ifdef dat4148
BYTE InOldH,InOld;//081015
#endif
//***************************************************************************	
void main (void)
{

#ifdef dat4148
//asm("nop");
#endif


	Prog();			//Programmazione iniziale  CPU



 WrtCmdEE=0;   //comando di scrittura al trimenti non legge

	ReadEEram();		//leggi tutta la EEram


//LATCbits.LATC0=1; // Reset //230616

//140917
//Dpsw = LeggiInput(1); //081015
Dpsw=0xFFFF;

//140917

	ProgSystem();		//programma F_MIS...
	
WdtPup=1; //081015

	Flag1=0;

	Cimp=0;		//290401controllo impedenza in uscita vado in Rx
	lamp=1;         //290401 led lamp
//140917 lamp=0;         //081015 led verde
lamp=1;         //140917 led verde
	Cont3=0; //020402
	//BitS=1;         //050501b
		Ricerca=1;  //default
	 PrimaVolta=1;//251111
#ifdef dat4188 || defined dat4130
	TimerStatus=0; //0810156
	bitStatus=0; //081015
#endif		
	EnWdt=0;
	EWdt=0;
	TimeoutWdt=0;

if(porta4==0)
 Init=1;
else Init=0;	
		
//----------------------------------------------------------


		//--------------------------------
//ABILITO INT uart
#if defined dat4188 || defined dat4130
BuffTX[24]=PwSaveL;//081015
#endif

		GIE=1;	//150302
		Crc=0xffff;
		contSpace=0;
		Ricerca=0;
		RicercaA=1;
		Cr=0;
		Primo=1;
		Delay=0;
//18032022 TimerStatus=36000; //081015
	if(Rtu==0)TMR1IE=1; //in ascii sempre abilitato
	else TMR1IE=0;


	TXIE=0;			//DISABILITO INTERR UARTTX
	
		//-------------------------------

N1=253; //aggiorna subito //081015
//N=9;
N=0;//11062020


//        ************ SESTESSO       *********************
	for (;;)
	{

unsigned int DpswL;//200616
//LATCbits.LATC0^=1;
yyy:

	if(Init==1&porta4==1) 
			Init=0;	//230301
//portb0=1;


		asm ("CLRWDT");
		VAL_FISSI(); //230301
//portb0=0;

/*
BYTE aa;

//yyy:
		asm ("CLRWDT");

int a;
for (a=0;a<30000;a++)
{
asm("nop");
}

aa=aa+1;
ScriviUscita(aa, aa); //081015

//goto yyy;
*/
	//-------timeout comandi di 3 Sec
   
/*140917

Timer1++;//200616

if (Timer1>1000) //200616 circa 100 mSec
{


//******************





//********************

//Dpsw = LeggiInput(1); //081015

//200616 2sec integrazione Dspsw
	DpswL = LeggiInput(1);
	if(DpswL == DpswOld)
	{
	DelayDpsw++;
	}else{
	DelayDpsw=0;
	}	

	if(DelayDpsw>50){ //5 sec
		Dpsw=DpswL;
		DelayDpsw=0;
	}
DpswOld=DpswL;	
//200616

Timer1=0;//200616
}


140917*/

//11062020
if ( (BuffTX[12]==':')&(BuffTX[13]=='<')&(BuffTX[14]==0x29)&(BuffTX[15]=='-')& Init==1 )  //  : < ) -
	Taratura=1;
else 
	Taratura=0;
//11062020

Dpsw=0xFFFF;//140917

//090917LATEbits.LATE0=1;//led RX 081015
//090917LATEbits.LATE1=1;//led TX 081015

if(OERR==1) {
CREN=0;CREN=1;}// luigi se OERR=1 non parte la RX e l'interrup RX

if (Rtu==0){
if ((RicercaA==0)&(Cont1>30))  //250501 ridotto a 1 secondO a 1200 =120 caratteri
{				// 14 Rx + 60 in TX
	Indice=0;
	IndiceTX=0;
	TXIE=0;			//disABILITO INTERR UARTTX         
	RCIF=0; //eventuale ricezione spuria;
	TMR1ON=1;
	TMR1IF=0;
	TMR1IE=1;
	RCIF=0;
	RCIE=1;
	RicercaA=1;
	cheksum=0;
	Primo=1;
	Cr=0;

	Delay=0;//delay

Cimp=0;   //290401 vai RX
//lamp=1;
}
}

	//-----------fine timeout comandi-----------
	


	//++++++++++++++++++++ aggiorno EEram un byte alla volta da 0 a 20
//                Read_Seq(N,1,N);             
	if (N1==254){ //060506 aggiorno ogni 254 giri
	N1=0;//060506
		VAL_FISSI(); //100301 //060506
//if(N<=12)
if(N<=17) //11062020
{

 if (N<=8){
		Read_Seq(N,1,N); //valori in EEram da 1 a 8
}
		if(N==9)
{ //Nome apparato 
			Read_Seq(N,4,9); //leggo e metto in NomApp da 9 a 12
}
if (N==13){Read_Seq(N+0x68-13,4,13); //leggo e metto in Versione 11062020


	}//N==13

if ( (N>13)&(N<=17 )){
		GIEs0  //TOLTO IN WrtEEram perche trasf avviene qui
		if (WrtCmdEE==0){
		BuffTX[N-2]=NomApp[N-14]; //12,13,14,15 11062020
		BuffTX[N-6]=Versione[N-14]; //16,17,18,19 //11062020
		}		
		GIE=1;
}

}//N<=20

            

           	N++;
		if (N==18) N=0; //11062020
//CCL=0b00110011;
	}//fine N1==255 //060506
	else N1++; //060506

if (TXIE==0&WrtCmdEE==0&Delay==0){ //SE  non trasmetto rispondo con vecchia velocita
	ProgSystem();  //AGGIORNO IL SISTEMA 040401
}

	//++++++++++++++++++++++
//***AGGIORNAMENTO DATI IN EERAM ******************************


//********************

//140507b	AggPorte();
AggPorte();//270714

			
//**********************
#if defined dat4188 || defined  dat4130
/*
///////////////////140507b
		if(WrtL==99){ //40006 Velocita
	TMR1ON=0;
		BuffTX[25]=TMR1H;
		BuffTX[24]=TMR1L;
		TMR1L=0;
		TMR1H=0;
	TMR1ON=1;
WrtL=0;
		}
*/
#endif
//////////////////////140507
#ifdef dat4148

//**********************
/*
		if(Clear==1){  //visto come abilitazione alla misura 1= conta
			 if(TMR1ON==0)
							TMR1ON=1;
		    	//	BuffTX[42]=TMR1H; //Cnt0
	     		//	BuffTX[43]=TMR1L;
		}else if(TMR1ON==1)	 
							TMR1ON=0; 
if (WrtCmdEE==0){// 181109 qui se il contatore incrementa leggo duo byte sfalsati
GIEs0
		    TempH=TMR1H; //Cnt0  leggo due volte 
	      	TempL=TMR1L;

		    TempH1=TMR1H; //Cnt0
	      	TempL1=TMR1L;

if( (TempH==TempH1)&(TempL==TempL1) ) {
OK:		    BuffTX[42]=TempH; //sono uguali OK
	      	BuffTX[43]=TempL;
}else{
		    TempH=TMR1H; //sono diversi 
						  //leggo ancora e devono essere uguali
	      	TempL=TMR1L;
			goto OK;
}

		   // BuffTX[42]=TMR1H; //Cnt0
	      //	BuffTX[43]=TMR1L;
GIE=1;
}
*/

	if((WrtLL==1)&&(Risposta==0)){ //

for (t4=WrtL;t4<=WrtH;t4++){



	 if(t4==18){

/*230216		
				if(ResCount==1){//resetto ogni volta che leggo

			    if(TMR1ON==1)
					TMR1ON=0;

				TMR1L=0;
				TMR1H=0;

	 	    	if(TMR1ON==0) 
					TMR1ON=1;

				}
*/
			if(ResCount==1)//resetto ogni volta che leggo //230216
			Cnt0=0; //230216 ex 10K


	}//t4==14
	else if(t4==14){  //20 byte

		if(ResCount1==1){//resetto ogni volta che leggo
		Cnt1=0;
		}
	}//t4==15

	else if(t4==15){

		if(ResCount2==1){//resetto ogni volta che leggo
		Cnt2=0;
		}
	}//t4==16

	else if(t4==16){

		if(ResCount3==1){//resetto ogni volta che leggo
		Cnt3=0;
		}
	}//t4==16
	else if(t4==17){

		if(ResCount4==1){//resetto ogni volta che leggo
		Cnt4=0;
		}
	}//t4==16

}//for

	
		 WrtLL=0;
		}//WrtLL==1
//////////////////////140507



#endif

GIEs0  // 66 cicli circa  al 111201 
if (WrtCmdEE==0) {//SE NON DEVO SCRIVERE PERCHE ARRIVATO MESSAGGIO




//GIEs0  // 66 cicli circa  al 111201 
	BuffTX[20]=0; //Timer delay tra RX e TX
	BuffTX[21]=TimDelay;

if( DpsWOn==0)//081015
{
	BuffTX[16]=0; //Velocita
	BuffTX[17]=CCL;

	BuffTX[18]=0; //Address
	BuffTX[19]=AAL;
}else
{
	BuffTX[16]=0; //Velocita Dpsw
	BuffTX[17]=CCL_;

	BuffTX[18]=0; //Address Dpsw
	BuffTX[19]=AAL_;
}

#if defined dat4188 || defined dat4130
	BuffTX[28]=PwSaveL; //PowerUp
	BuffTX[29]=SaveL;


	BuffTX[30]=0; //Wdt timer
	BuffTX[31]=WdtTimer;
#else ifdef dat4148

	BuffTX[22]=0; //Wdt timer 040502
	BuffTX[23]=WdtTimer;

#endif
	
//GIE=1;	

}// fine di WrtCmdEE==0
GIE=1;
//**********************************************
#if defined dat4188 || defined dat4130
if (WrtCmdEE==1)
{
	for (;WrtL<=WrtH;WrtL++)
	{
	//FlagComEsec=1;        //non accettare comandi
	switch (WrtL) 
  	 {
//*11062020
 		case(1): //40002-03 Vers Firmware
		case(2):
if(Taratura==1){
	for (t4=0;t4<=3;t4++){
		asm("clrwdt");
		portb1=0; //abilito scrittura  010201
		WrtEE(0x68+t4,BuffTX[8+t4]);  //da loc 16 a 19 in EEprom
		portb1=1; //disabilito scrittura  010201
	}
}

//11062020
 		case(5): //40006 Velocita
		(BuffTX[17]=BuffTX[17]&0x7f);
		CCL=BuffTX[17];
		Wrt_Seq(2,1,2); //
		break;	

 		case(6): //40007 Address
		AAL=BuffTX[19];
		Wrt_Seq(0,1,0); //
		break;	

 		case(7): //40008 delay tx rx
		TimDelay=BuffTX[21];
		Wrt_Seq(7,1,7); //
		break;	
#if defined dat4188 || defined dat4130
 		case(11): //40012 OutPup e OutSave	
                PwSaveL=BuffTX[28]; //PwSaveL 141202
		Wrt_Seq(4,1,4); //
                SaveL=BuffTX[29]; //PwSaveL
		Wrt_Seq(6,1,6); //
		break;	
#endif
 		case(12): //40013 Wdt Timer
		WdtTimer=BuffTX[31];
		Wrt_Seq(8,1,8); //
		break;	


 		case(3): //40004-05 nOME APPARATO 281201
		case(4):
	for (t4=0;t4<=3;t4++){
		asm("clrwdt");
		portb1=0; //abilito scrittura  010201
		WrtEE(9+t4,BuffTX[12+t4]);  //da loc 12 a 15 in EEprom
		portb1=1; //disabilito scrittura  010201
	}
  	 	break;

  	 }//fine switch
	}//fine for next
//FlagComEsec=0;        // accetta comandi
WrtCmdEE=0;
}//fine WrtCmdEE

#else ifdef dat4148

if (WrtCmdEE==1)
{
	for (;WrtL<=WrtH;WrtL++)
	{
	//FlagComEsec=1;        //non accettare comandi
	switch (WrtL) 
  	 {
/*
 		case(18): //011107
		TMR1ON=0;
		 TMR1H= BuffTX[42];
	     TMR1L=BuffTX[43];
		TMR1ON=1;
		break;
*/

//*11062020
 		case(1): //40002-03 Vers Firmware
		case(2):
if(Taratura==1){
	for (t4=0;t4<=3;t4++){
		asm("clrwdt");
		portb1=0; //abilito scrittura  010201
		WrtEE(0x68+t4,BuffTX[8+t4]);  //da loc 16 a 19 in EEprom
		portb1=1; //disabilito scrittura  010201
	}
}

//11062020

 		case(5): //40006 Velocita
		(BuffTX[17]=BuffTX[17]&0x7f);
		CCL=BuffTX[17];
		Wrt_Seq(2,1,2); //
		break;	

 		case(6): //40007 Address
		AAL=BuffTX[19];
		Wrt_Seq(0,1,0); //
		break;	

 		case(7): //40008 delay tx rx
		TimDelay=BuffTX[21];
		Wrt_Seq(7,1,7); //
		break;	
/*040502
 		case(11): //40012 OutPup e OutSave	
		PwSaveL=BuffTX[29]; //PwSaveL
		Wrt_Seq(4,1,4); //
		SaveL=BuffTX[28]; //PwSaveL
		Wrt_Seq(6,1,6); //
		break;	
*/
// 		case(12): //40013 Wdt Timer
 		case(8): //40013 Wdt Timer  221104
		WdtTimer=BuffTX[23];//040502
		Wrt_Seq(8,1,8); //
		break;	


 		case(3): //40004-05 nOME APPARATO 281201
		case(4):
	for (t4=0;t4<=3;t4++){
		asm("clrwdt");
		portb1=0; //abilito scrittura  010201
		WrtEE(9+t4,BuffTX[12+t4]);  //da loc 12 a 15 in EEprom
		portb1=1; //disabilito scrittura  010201
	}
  	 	break;

  	 }//fine switch
	}//fine for next
//FlagComEsec=0;        // accetta comandi
WrtCmdEE=0;
}//fine WrtCmdEE
#endif
//*********
//*********/





#ifdef dat4148
					//salita discesa
//InOldH=ByteInH;

GIEs0; //030502
BuffTX[28]=BuffTX[28] | (ByteIn & (~InOld) );   //latch su salita
BuffTX[30]=BuffTX[30] | ((~ByteIn) & InOld ); //latch su discesa
GIE=1;
InOld=ByteIn;

GIEs0;
BuffTX[29]=BuffTX[29] | (ByteInH & (~InOldH) );   //latch su salita 206010
BuffTX[31]=BuffTX[31] | ((~ByteInH) & InOldH ); //latch su discesa
GIE=1;
InOldH=ByteInH;
InOld=ByteIn;


//**********************

#endif

#ifdef dat4130
GIEs0
BuffTX[23]=BuffTX[23] | (ByteInH & (~InOld) );   //latch su salita
BuffTX[22]=BuffTX[22] | ((~(ByteInH*16)) & (InOld*16) ); //latch su discesa
GIE=1;
//InLatch1=BuffTX[23];
//InLatch0=BuffTX[22];
InOld=ByteInH;
#endif
/*

//**************************************************
if(Cont3>=6){ //0.5 secondi circa al 020402 190506
	if (EnWdt==1)
	{
		if (Cont2<Wdt){	Cont2++;TimeoutWdt=0;}	//watch dog timer
		else {TimeoutWdt=1;EWdt=1;}
	}	 
	else {Cont2=0;TimeoutWdt=0;}
	
      

//**********140301 ******led
	if(TimeoutWdt==1){
		if (lampbit==1){
		lampbit=0;lamp=0;}
		else{
		lampbit=1;lamp=1;}
	}
else lamp=1;			
//************************
Cont3=0;
}else Cont3++;//fine cont3

	*/
}      

//        *********** FINE SESTESSO   *******************

}
//          ******  FINE MAIN       ************************************
/*************************************************************************
        EEram                   EEram[]
*************************************************************************/


void ReadEEram(void)
{

   //  Read_Seq(0,10,0); //081015
Read_Seq(0,17,0); //11062020


	
}



//----------------**********************************************
/*
void ResChip(void)
{
	resAD=0;	//resetta AD7705
	csAD=0;		//chip sel AD7705
#asm
	nop
	nop
	nop
	nop
	nop
#endasm
	resAD=1;	//libera reset		
}
*/
//-----------------*******************************************************




void ProgSystem(void)
{

/*
Dpsw1 (DpswL) 1   			   2  3         4  5  6  	7-8
			  Rtu=On	None  On On   2400  ON OF OF
			  Asci=Off	even  OF ON   4800  OF ON OF
						odd   ON OF   9600  ON ON OF
						Mark  OF OF   19200 OF OF ON
									  38400 ON OF ON						
									  57600 OF ON ON
									 115200 ON ON ON
									 	





DpSw2 (DpswH) Address
*/


BYTE Temp;//081015

if(Dpsw!=0xffff)  //Da Dpsw
{
DpsWOn=1;

Temp=(BYTE)Dpsw&0b000000000111000;
Temp=~Temp;
Temp=Temp>>3;
Temp=Temp&0b00000111;  //velocita
CCL_|=Temp;  //0b0000 0101
Temp=Temp|0b11111000;
CCL_&=Temp; //0b1111 1101


Temp=(BYTE)Dpsw&0b0000000000000110; //parita 110000;
//Temp=~Temp;
Temp=Temp<<3;
Temp=Temp&0b00110000;  //parita
CCL_|=Temp;  //0b0000 0101
Temp=Temp|0b11001111;
CCL_&=Temp; //0b1111 1101


if(Dpsw&0b0000000000000001)
{ //Rtu
CCL_&=0b10111111;
//CCL_|=0b01000000;
}
else{ 
CCL_|=0b01000000;
//CCL_&=0b10111111;
}

AAL_=~(BYTE)(Dpsw>>8);//address

AAL=AAL_;
CCL=CCL_;
}else
DpsWOn=0;



//***********251111
     if (Init==1) {  //060506 fino ad abi: cambiato
//020202
	if(SPBRG!=47) SPBRG=47; //460800/9600 261111
//020202	Val=254;//210102 3.5 caratt    3.75 mSec
	Val=184;// 31,46(interrup)+1010=1041 1/9600*10 N=1863
	ValH=248;
	Rtu=1;
	NoveBit=0;//150714 081015
/*
Mark=0;//081015
Even=0;
Space=0;

Odd=0;
*/
	goto ab1;
	}


//12102021
if( ( (BuffTX[8]=='S')&&(BuffTX[9]=='S') ) || (BuffTX[11]=='H') )
	flagSielco=1;
else
	flagSielco=0;
//12102021


//******RTU
if ((CCL&0b01000000)==0) Rtu=0;
else Rtu=1;
//Rtu=0;  //151201
//*********

//Parita********110102
/*
		Even	Odd
None(Space)	0	0	
Even(pari)	0	1
Odd (dispari)	1	0
Mark		1	1
			8bit  9bit
NoveBit		0	   1        //150714 081515
*/

/* 
ASCII
	sempre a 8 bit
	7+ parita odd even space mark non c'e' il none
RTU
	8 bit + parita odd even space (9 bit)
	8 bit + parita mark e' = a 8 bit none (8 bit)

 */


if(Rtu==0) //ASCII //081015  040316
{


t4=CCL&0b00110000;  //30 byte //era errato 040316
if (t4==0) Mark=1;	//00
else Mark=0;
if (t4==16) Even=1;	//01
else Even=0;
if (t4==48) Space=1;	//11
else Space=0;
if (t4==32) Odd=1;	//10
else Odd=0;


}else//RTU
{

if(flagSielco==0)//12102021
{
	t4=CCL&0b00110000;  //30 byte //era errato 040316
	if (t4==0) Mark=1;	//00
	else Mark=0;
	if (t4==16) Even=1;	//01
	else Even=0;
	if (t4==48) Space=1;	//11
	else Space=0;
	if (t4==32) Odd=1;	//10
	else Odd=0;
	
	if(t4!=0) // se richiesta parita ho novebit parita mark=none 8 bit
	NoveBit=1;
	else
	NoveBit=0;
}else{ //Sielco=1
	Mark=1;
	NoveBit=0;
}


}

//081015
/*
Even=1;
Odd=0;
Mark=0;
Space=0;
*/
//**************
switch (CCL&0b00000111)
//switch (CCL)
{
//	case (0):// non c'e'
//	{
//	if(SPBRG!=383) SPBRG=383; //1200 a 7372800 060506
//	Val=42;// 31,46(interrup)+8302=8333 1/1200*10 N=15317
//	ValH=196;
//	break;
//	}
	case (1):
	{
	if(SPBRG!=191) SPBRG=191; //2400 a 7372800 060506
//020202	Val=247;//210102  3.6 caratt  15.5 mSec
	Val=50;// 31,46(interrup)+4135=4166 1/2400*10 N=7629
	ValH=226;
	break;
	}
	case (2)://4800
	{
	if(SPBRG!=95) SPBRG=95; //4800 a 7372800 060506
//020202	Val=252;//210102  3.3 caratt  7.2 mSec
	Val=31;// 31,46(interrup)+2052=2083 1/4800*10 N=3808
	ValH=241;
	break;
	}
	case (3): //9600
	{
	if(SPBRG!=47) SPBRG=47; //9600 a 7372800 060506
//020202	Val=254;//210102 3.5 caratt    3.75 mSec
	Val=184;// 31,46(interrup)+1010=1041 1/9600*10 N=1863
	ValH=248;
	break;
	}
	case (4):  //19200
	{
//020202	Val=255;//210102 3.5 caratt    1.75 mSec
	Val=73;// 31,46(interrup)+488=520 1/19200*10 N=950
//	ValH=252;
	ValH=248;//10062021
	if(SPBRG!=23) SPBRG=23; //19200 a 7372800 060506
	break;
	}
	case (5):  //38400
	{
//020202	Val=255;//210102            1.75 mSec
	Val=89;// 31,46(interrup)+229=260.41 1/38400*10 N=422
	ValH=254;
	if(SPBRG!=11) SPBRG=11; //38400 a 7372800 060506
	break;
	}
	case (6):  //57600
	{
	Val=251;// 31,46(interrup)+141.5=173 1/57600*10 N=261
	ValH=254;
	if(SPBRG!=7) SPBRG=7; //57600 a 7372800 060506 230216
	break;
	}
	case (7):  //115200
	{
//020202	
	Val=153;//100; //153;// 31,46(interrup)+55.29=86.75 1/115200*10 N=102
	ValH=255 ; // a 115200 sono al limite con Val=153
	if(SPBRG!=3) SPBRG=3; //115200 a 7372800 060506
	break;
	}
default:

	if(SPBRG!=11) SPBRG=11; //9600 a 7372800 060506
//020202	Val=254;//210102 3.5 caratt    3.75 mSec
	Val=184;// 31,46(interrup)+1010=1041 1/9600*10 N=1863
	ValH=248;



}//--FINE SWITCH--------------FINE VELOCITA' SERIALE----------------
ab1:
asm("nop");     //060506



}//FINE CALL




//********************************
void VAL_FISSI(void)  //30 bytes 230301
{
//return;
//
//watch_dog**************************************
	OPTION_REG=0b10001110; //161011 wdt non dipende da tmr0
							// ma da config1 e config2 e wdtcon
if(WDTCON!=0b0001001)
   WDTCON=0b00010001; // WDT On e 512 mS 161011
//if(WDTCON!=0b00011001)
//	WDTCON=0b00011001; // WDT On e 4 S 161011
//PORT B****************************************
//	TRISB=0b00100000;  //081015


#ifdef dat4188
	TRISB=0b00100001;       //140917
#endif
#ifdef dat4130
	TRISB=0b00100001;       //250917
#endif
# ifdef dat4148
	TRISB=0b10111111;     //250917
#endif   

//	portb0=1;            //alim eeprom
//	portb1=1;            // wrt disable        
//PORT A****************************************
#ifdef dat4188
	TRISA=0b00010000;       //porta4 init
#endif
#ifdef dat4130
	TRISA=0b00011111; //250917
#endif
#ifdef dat4148
	TRISA=0b00011111;
#endif   

//PORT C****************************************
#ifdef dat4188 //250917
	TRISC=0b10000000;  //140917
#endif
#ifdef dat4130 //250917
	TRISC=0b10000000;  //140917
#endif
#ifdef dat4148 //250917
	TRISC=0b10001111;  //140917
#endif


//INTERRUP***************************************

	GIEs0;          //150301 dis tutti interrup
	PEIE=1;		//interrup di destra
//	TMR1IE=1;       //timer1 interr

if(Rtu==1){
//if (TMR1ON) T1CON=0b00000101;	//tmr1on ecc 200502 in Rtu vedo Tmr1on
//}
//else T1CON=0b00000101;	//tmr1on ecc 200502 in Ascii sempre abilitato
if (TMR1ON) T1CON=0b00100101;	//tmr1on ecc //261111
}
//else T1CON=0b00000101;	//tmr1on ecc 200502 in Ascii sempre abilitato
else T1CON=0b00100101;	//tmr1on ecc 261111 presc 1:4


	TMR2IE=0;       //timer2 interr
	CCP1IE=0;	//PWM1 INTERR
	CCP2IE=0;	//PWM2 INTERR
	SSPIE=0;	//PORTA SSP INTERRUP
	T0IE=0;		//
	INTE=0;		//
//121011	RBIE=0;		//
//if(TXIE==0) RCIE=1 ;  	//RX INTERR 080301
	//TXIE= ;	//TX INTERR
	GIE=1;          //150301 abil tutti interrup
	
//timer0*************************************
//timer1*************************************
//	T1CON=0b00000101;	//tmr1on ecc 261111
//timer2*************************************
	T2CON=0b00000000;	//tmr2 off
//CCP1*************************************
	CCP1CON=0;		//CCP1CON OFF
//CCP2*************************************
	CCP2CON=0;		//CCP2CON OFF
//SSPCON*************************************
//	SSPCON=0b00110010;	//sspcon on

//200616 if((SSPCON1&0b00111111)!=0b00111010) //150312
//200616	SSPCON1=0b00111010;	//sspcon on 261111  SPI Master mode, clock = FOSC/(4 * (SSPADD+1))(5)
//200616 if(SSPADD!=63)  //100 Khz??
//200616 	SSPADD=63;

//200616
/*140917
if((SSPCON1&0b00001111)!=0b00001010){ //150312
	SSPCON1!=0b00001010;	//sspcon on 261111  SPI Master mode, clock = FOSC/(4 * (SSPADD+1))(5)
	SSPCON1&=0b11111010;	//sspcon on 261111  SPI Master mode, clock = FOSC/(4 * (SSPADD+1))(5)
}

if (SSPEN!=1)
	SSPEN=1;

if(SSPADD!=63)  //100khz??
	SSPADD=63;
//200616

if(CKP!=1)
 CKP=0;//200616 mode 1,1
if(CKE!=0)
 CKE=1;
*/


SSPCON1=0; //140917

//******************************************
//Uart TX	//080301

//******************************************************
//solo per Pic16c76 16f76

//	ADCON0=0;  //DISAB. 	ADC
//	ADCON1=0b00001111; // input digitali su portaA



	ADCON0=0;  //DISAB. 	ADC
//	ADCON1=0b00001111; // input digitali su portaA
//121011	ADCON1=0b00000111; // input digitali su portaA va bene anche per 16f876
					//241108



//*********************


if((TXIE==0)&&(RCIF==0)){ //PROBABILMENTE QUESTO IF E' ESAGERATO 
GIEs0;			 //credo si possa sempre settare RCIE e gli altri

RCIE=1 ;  	//RX INTERR 080301

if(NoveBit==1&Rtu==1)
TX9=1;//0;  150714  081015
else
TX9=0;  //150714


TXEN=1;
//BRGH=0;//081015
SYNC=0;

//Uart RX**********************************
SPEN=1;
CREN=1;

if(	BRGH!=0)
		BRGH=0;		//;BAUD RATE SELECT BIT	 !! importante non variare sempre 081015
if(	BRG16!=0)
		BRG16=0; //250907 //se BRG16=0 SPBRGH non serve


if(NoveBit==1&Rtu==1)
RX9=1;//0;  150714  081015
else
RX9=0;  //150714

GIE=1;
//****************************************
}



//111011	OPTION=0b10001110; //wdt 110 prescaler 64*30 ms=1.92 sec
	OSCTUNE=0;
	WDTCON=0b00010001; //111011 256 msec wdt
		if((OSCCON&0b01110000)!=0b01110000) //8 mHZ 070408
				OSCCON=0b01110000; //8 mHZ pLL DISABIL

		if((ANSELA&0b00111111)!=0) //ANalog alti digitali 
				ANSELA=0; //

		if((ANSELB&0b00111111)!=0) //ANalog alti digitali 
				ANSELB=0; //

//090917		if((ANSELD&0b00111111)!=0) //ANalog alti digitali 081015
//090917				ANSELD=0; //

//090917		if((ANSELD&0b0000111)!=0) //310117
//090917				ANSELD=0; //




		LCDCON=0; 
		LCDSE0=0;
		LCDSE1=0;

		CPSCON0=0;

//		BRGH=0;		//;BAUD RATE SELECT BIT	
//		BRG16=0; //250907 //se BRG16=0 SPBRGH non serve
CCP3CON=0;		//CCP2CON OFF

asm("nop");
}
//************


/**************/

void AggPorte()
{


int DelWDog; //010706
	
//#ifdef dat4188
#if defined  dat4188 ||  defined dat4130  //250917
GIEs0    // 44 byte
if(TimeoutWdt==1)BuffTX[24]=SaveL;
//(EWdt==1)BuffTX[24]=SaveL;
t4=BuffTX[24];
t4a=t4;

GIE=1;
/*
#ifdef dat4188 //250917
if(Status==0){ //Corto circuito
//t4a=0;t4=0;TimerStatus=0;bitStatus=1;
t4a=0xff;t4=0xff;TimerStatus=0;bitStatus=1;
BuffTX[24]=0x0;
}
/*
else {//sTATUS = 1 No CC
//bitStatus=0;

if (TimerStatus<=32000)
		TimerStatus++;  // 12 secondi circa
}

if(TimerStatus<=31000)
	{t4a=0;t4=0;bitStatus=1;} // da 0 a 31000 le porte sono bloccate circa 10 sec
*/
//#endif

//*****18032022
#ifdef dat4188 //250917
if(Status==0){ //Corto circuito
TimerStatus++;

	if(TimerStatus>32000) //allarme
	{
	t4a=0xff;t4=0xff;TimerStatus=0;bitStatus=1;
	BuffTX[24]=0x0;
	}


}else  //aperto
	TimerStatus=0;

#endif
//**18032022




//*******080806


BYTE Out;
Out=0;
#ifdef dat4130
t4a=~t4a; //nego input  //201206
#endif
if (t4a&0b00000001) 
{Out|=0b00000001;
Out0=0;
}  
else 
Out0=1;

if (t4a&0b00000010) 
		{Out|=0b00000010;Out1=0;}
else 
	Out1=1;
if (t4a&0b00000100) {Out|=0b00000100;Out2=0;}
else Out2=1;
if (t4a&0b00001000) {Out|=0b00001000;Out3=0;}
else Out3=1;


#if defined dat4188
//t4=~t4; //nego input   201206
if (t4&0b00010000) {Out|=0b00010000;Out4=0;}
else Out4=1;
if (t4&0b00100000) {Out|=0b00100000;Out5=0;}
else Out5=1;
if (t4&0b01000000) {Out|=0b01000000;Out6=0;}
else Out6=1;
if (t4&0b10000000) {Out|=0b10000000;Out7=0;}
else Out7=1;
#endif

#endif

/*
//****byte di input*** 180706 cambia tutto *******
// 730 uSec per leggere 8 bit @7.37 mHz
//PL=1; asm("nop");asm("nop");  // carica i dati
PL=0; asm("nop");asm("nop");
PL=1; asm("nop");asm("nop");
//ByteIn=0;
for (t4=8;t4>=1;t4--) {
//CK=1; asm("nop");asm("nop");  // Shifta
ByteIn=ByteIn<<1;
	if( DataIn==1)  ByteIn=ByteIn|0b00000001;
	else ByteIn=ByteIn&0b11111110;
CK=0; asm("nop");asm("nop");
CK=1; asm("nop");asm("nop");



}
*/
#ifdef dat4148
/*
char TT4,TT5;
//011107*************
//TT5=(ByteIn^ByteInOld); //se c'e' variazione
//TT4=((~ByteIn)&(ByteInOld)); //011107  0-->1  

TT5=(ByteIn^InOld); //se c'e' variazione
TT4=((~ByteIn)&(InOld)); //011107  0-->1
TT4=TT4&TT5;
InOld=ByteIn;

if((TT4&0b00000001) && (Clear1==1)) 
									{Cont(0)}  //Cnt1++;
if((TT4&0b00000010) && (Clear2==1)) {Cont(2)}  //Cnt1++;
if((TT4&0b00000100) && (Clear3==1)) {Cont(4)}  //Cnt2++;
if((TT4&0b00001000) && (Clear4==1)) 
									{Cont(6)}  //Cnt4++;

// 240316if((TT4&0b0001000) && (Clear==1)) {Cont(8)} //230216 contatore 4
//230316if((TT4&0b0001000) && (Clear5=1)) {Cont(8)} //230216 contatore 4
if((TT4&0b00010000) && (Clear5=1)) {Cont(8)} //230216 contatore 4


if((TT4&0b00100000) && (Clear6==1)) {Cont(10)}

if((TT4&0b01000000) && (Clear7==1)) {Cont(12)}
if((TT4&0b10000000) && (Clear8==1)) {Cont(14)}
//011107*************


BYTE Temp1,Temp2;
Temp1=PORTA;
Temp1=Temp1&0b00001111;

Temp2=PORTB;
Temp2=Temp2&0b00001111;
Temp2=Temp2<<4;

ByteInH=Temp1|Temp2;

ByteInH=(~ByteInH);//&0b00001111; //negato o complemento a 1
t4=ByteInH;
GIEs0
BuffTX[27]=t4;
GIE=1;

ByteIn=PORTD;
*/


char TT4,TT5;
t4=0;
if (In0==0) t4+=1;
if (In1==0) t4+=2;
if (In2==0) t4+=4;
if (In3==0) t4+=8;
if (In4==0) t4+=16; //030502
if (In5==0) t4+=32;
if (In6==0) t4+=64;
if (In7==0) t4+=128;
ByteIn=t4;
GIEs0
BuffTX[26]=t4; //setto   i primi otto
GIE=1;

//011107*************
//InOld=ByteIn;
TT4=((~ByteIn)&(InOld)); 

if((TT4&0b00000001) && (Clear1==1)) 
									{Cont(0)}  //Cnt1++;
if((TT4&0b00000010) && (Clear2==1)) {Cont(2)}  //Cnt1++;
if((TT4&0b00000100) && (Clear3==1)) {Cont(4)}  //Cnt2++;
if((TT4&0b00001000) && (Clear4==1)) 
									{Cont(6)}  //Cnt4++;

// 240316if((TT4&0b0001000) && (Clear==1)) {Cont(8)} //230216 contatore 4
//230316if((TT4&0b0001000) && (Clear5=1)) {Cont(8)} //230216 contatore 4
if((TT4&0b00010000) && (Clear5==1)) {Cont(8)} //230216 contatore 4


if((TT4&0b00100000) && (Clear6==1)) {Cont(10)}

if((TT4&0b01000000) && (Clear7==1)) {Cont(12)}
if((TT4&0b10000000) && (Clear8==1)) {Cont(14)}
//011107*************



t4=0;                      //030502
if (In8==0) t4+=1;
if (In9==0) t4+=2;
if (In10==0) t4+=4;
if (In11==0) t4+=8;
ByteInH=t4;
GIEs0
BuffTX[27]=t4; //setto  ultimi 4 
GIE=1;

#endif



#ifdef dat4130

char TT4,TT5;
//011107*************
//TT5=(ByteIn^ByteInOld); //se c'e' variazione
//TT4=((~ByteIn)&(ByteInOld)); //011107  0-->1  

TT5=(ByteIn^InOld); //se c'e' variazione
TT4=((~ByteIn)&(InOld)); //011107  0-->1
TT4=TT4&TT5;
//InOld=ByteIn;
/*
if((TT4&0b00000001) && (Clear1==1)) 
									{Cont(0)}  //Cnt1++;
if((TT4&0b00000010) && (Clear2==1)) {Cont(2)}  //Cnt1++;
if((TT4&0b00000100) && (Clear3==1)) {Cont(4)}  //Cnt2++;
if((TT4&0b00001000) && (Clear4==1)) 
									{Cont(6)}  //Cnt4++;

// 240316if((TT4&0b0001000) && (Clear==1)) {Cont(8)} //230216 contatore 4
//230316if((TT4&0b0001000) && (Clear5=1)) {Cont(8)} //230216 contatore 4
if((TT4&0b00010000) && (Clear5=1)) {Cont(8)} //230216 contatore 4


if((TT4&0b00100000) && (Clear6==1)) {Cont(10)}

if((TT4&0b01000000) && (Clear7==1)) {Cont(12)}
if((TT4&0b10000000) && (Clear8==1)) {Cont(14)}
//011107*************
*/

BYTE Temp1,Temp2;
Temp1=PORTA;
Temp1=Temp1&0b00001111;
/*
Temp2=PORTB;
Temp2=Temp2&0b00001111;
Temp2=Temp2<<4;
*/

ByteInH=Temp1;

ByteInH=(~ByteInH)&0b00001111; //negato o complemento a 1
t4=ByteInH;
GIEs0
BuffTX[22]|=t4; //setto gli uni su gli ultimo 4 
t4|=0b11110000;
BuffTX[22]&=t4; // setto gli zeri sugli ultimi 4
GIE=1;
#endif





//090917 ByteIn=PORTD;
#ifdef dat4188 //250917
PL=0; asm("nop");asm("nop");
PL=1; asm("nop");asm("nop");
//ByteIn=0;
for (t4=8;t4>=1;t4--) {
//CK=1; asm("nop");asm("nop");  // Shifta
ByteIn=ByteIn<<1;
	if( DataIn==1)  ByteIn=ByteIn|0b00000001;
	else ByteIn=ByteIn&0b11111110;
CK=0; asm("nop");asm("nop");
CK=1; asm("nop");asm("nop");
}



//140917***************
//ByteIn=PORTA;

ByteIn=(~ByteIn);//&0b00001111; //negato o complemento a 1

t4=ByteIn;
GIEs0



BuffTX[22]=t4;


//*****210116
GIEs0; //030502
BuffTX[32]=BuffTX[32] | (ByteIn & (~InOld) );   //latch su salita
BuffTX[33]=BuffTX[33] | ((~ByteIn) & InOld ); //latch su discesa
GIE=1;
InOld=ByteIn;
//210116



#endif  //dat4188

//lampada led 140301****************
//**************************************************
//EnWdt=1;Wdt=20;
#ifdef dat4188
DelWDog=5000; //200616 
#else
DelWDog=8000; 
#endif

if(Cont3>=DelWDog){ //0.5 secondi circa  140202 060506 010706
	if (EnWdt==1)
	{
		if (Cont2<WdtTimer){	Cont2++;TimeoutWdt=0;}	//watch dog timer
		else {TimeoutWdt=1;EWdt=1;}
	}	 
	else {Cont2=0;TimeoutWdt=0;}
	
      

//**********140301 ******led
#if defined  dat4188 || defined dat4130
 	if(TimeoutWdt==1|bitStatus==1){ //080806
//	if(EWdt==1){
		if (lampbit==1){
		//140917lampbit=0;lamp=0;}
		lampbit=0;lamp=1;}
		else{
		//140917lampbit=1;lamp=1;}
		lampbit=1;lamp=0;}
	}
//140917else lamp=0;	//081015
else lamp=1;	//081015
#else ifdef dat4148

	if(TimeoutWdt==1){ //080806
//	if(EWdt==1){
		if (lampbit==1){
		//140917 lampbit=0;lamp=0;}
		lampbit=0;lamp=1;}
		else{
		//140917 lampbit=1;lamp=1;}
		lampbit=1;lamp=0;}
	}
//140917 else lamp=0;	//081015
else lamp=1;	//081015
#endif		
//************************

Cont3=0;
}else Cont3++;//fine cont3

Timer2++; //200616
if (Timer2>1000)//200616  circa 100 mSec
{
#if defined  dat4188 || defined dat4130 
//140917 ScriviUscita(Out, ByteIn); //081015
#else ifdef dat4148
//140917 ScriviUscita(ByteInH, ByteIn); //081015
#endif
Timer2=0;//200616
}

//if (TimeoutWdt==1)FlagLamp=1;
//else FlagLamp=0;
//********************************


}
