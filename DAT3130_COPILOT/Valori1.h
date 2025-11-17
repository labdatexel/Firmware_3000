//come valori2.h ma con la struttura e l'unione dichiarata interna
//viene chiamato solo da i7000.c

//180706
//       Out7... Out4 sono gli stessi
//       Out0....Out3 cambiano da potrtaB a portaC

#include <pic.h>

#define	PORTBIT(adr, bit)	((unsigned)(&adr)*8+(bit))
//static bit	Out0  @	PORTBIT(PORTB, 2);
//static bit	Out1  @	PORTBIT(PORTB, 3);
//static bit	Out2  @	PORTBIT(PORTB, 4);
//static bit	sclk @	PORTBIT(PORTB, 6);
//static bit	sdata @	PORTBIT(PORTB, 5);

static bit	sclk @	PORTBIT(PORTB, 2); //170607
static bit	sdata @	PORTBIT(PORTB, 3); //170607
static bit	DataIn    @	PORTBIT(PORTB, 5);
static bit	Carry    @	PORTBIT(STATUS, 0); //260906
#ifdef dat4188
static bit      Cimp      @     PORTBIT(LATB, 4);  //081015
#endif
#ifdef dat4130
static bit      Cimp      @     PORTBIT(LATC, 4);  //081015
#endif
#ifdef dat4148
static bit      Cimp      @     PORTBIT(LATC, 4);  //250917
#endif

static bit      portb0    @     PORTBIT(PORTB, 0);
static bit      portb1    @     PORTBIT(PORTB, 1);//100301
//static bit      Out3      @     PORTBIT(PORTB, 7);



#ifdef dat4188 //250917
	static bit	Out3	@ 	PORTBIT(PORTC, 0); //140917
	static bit	Out2    @	PORTBIT(PORTC, 1);
	static bit	Out1    @	PORTBIT(PORTC, 2);
	static bit	Out0    @	PORTBIT(PORTC, 3);
		
	static bit	Out7  @	PORTBIT(PORTA, 0); //140917
	static bit	Out6  @	PORTBIT(PORTA, 1);
	static bit	Out5  @	PORTBIT(PORTA, 2);
	static bit	Out4  @	PORTBIT(PORTA, 3);

#endif	
 

/*
#ifdef dat4130
	static bit	Out3	@ 	PORTBIT(PORTC, 0); //
	static bit	Out2    @	PORTBIT(PORTC, 1);
	static bit	Out1    @	PORTBIT(PORTC, 2);
	static bit	Out0    @	PORTBIT(PORTC, 3);
	
#endif
*/    //090620 
   
#ifdef dat4130 //090620
	static bit	Out3	@ 	PORTBIT(PORTC, 3); 
	static bit	Out2    @	PORTBIT(PORTC, 2);
	static bit	Out1    @	PORTBIT(PORTC, 1);
	static bit	Out0    @	PORTBIT(PORTC, 0);
	
#endif    //090620 

#ifdef dat4148
static bit	In0	@ 	PORTBIT(PORTA, 0);
static bit	In1	@ 	PORTBIT(PORTA, 1);
static bit	In2	@ 	PORTBIT(PORTA, 2);
static bit	In3	@ 	PORTBIT(PORTA, 3);

static bit      In4     @       PORTBIT(PORTC, 0);//020502
static bit      In5    @        PORTBIT(PORTC, 1);//020502
static bit      In6    @        PORTBIT(PORTC, 2);//020502
static bit      In7    @        PORTBIT(PORTC, 3);//020502

static bit      In8  @  PORTBIT(PORTB, 2); //020502
static bit      In9  @  PORTBIT(PORTB, 3); //020502
static bit      In10  @ PORTBIT(PORTB, 4); //020502
static bit      In11      @     PORTBIT(PORTB, 7);//020502

	
#endif


 


//static bit	Status  @	PORTBIT(PORTB, 5);//081015
#ifdef dat4188
static bit	Status  @	PORTBIT(PORTB, 0);//140917
#endif
//180706

#define	IOBIT_B(adr, bit)	((unsigned)(&adr)*8+(bit))
//static bit	dir_sclk  @	IOBIT_B(TRISB, 6);
//static bit	dir_sdata @	IOBIT_B(TRISB, 5);
static bit	dir_sclk  @	IOBIT_B(TRISB, 2); //180607
static bit	dir_sdata @	IOBIT_B(TRISB, 3);//180607

//portac++++++++++++++++++


//static bit	ComLine    @	PORTBIT(PORTC, 4);

//static bit	ComLine    @	PORTBIT(PORTB, 4); //180607

//static bit	portc5    @	PORTBIT(PORTC, 5); // serve come trigger
#ifdef dat4188
static bit	PL    @	PORTBIT(PORTC, 5); // 180706
static bit	CK    @	PORTBIT(PORTC, 4); // 180706
static bit	DataIn    @	PORTBIT(PORTB, 5); // 140917
#endif
//fine portac+++++++++++++++++++++++++

//portaa++++++++++++++++++

//static bit	In0	@ 	PORTBIT(PORTA, 0);  //180706
//static bit	In1	@ 	PORTBIT(PORTA, 1);
//static bit	In2	@ 	PORTBIT(PORTA, 2);
//static bit	In3	@ 	PORTBIT(PORTA, 3);

static bit	porta4  @	PORTBIT(PORTA, 4);
static bit	lamp   @	PORTBIT(PORTA, 5); //led 140301
//fine portaa+++++++++++++++++++++++++


/***************			//  Addr EEram

# define AAL  		EEram[0]       // ADDRESS 
# define TTL  		EEram[1]       // INPUT RANGE 
# define CCL  		EEram[2]       // BAUD RATE 

*********************/
/************************************
		Eram[]		EErom[]
AAL		0		0
TTL		1		1
CCL		2		2

PwSaveH		3               3   previsti 8 +8 output
PwSaveL		4               4   previsti 8 +8 output
SaveH		5               5   previsti 8 +8 output
SaveL		6               6   previsti 8 +8 output



TimDelay        7		7
WdtTimer        8               8
Nome Apparato   9               9 - 12 solo in EEprom 
				ritorno in EEram[9]
************************************/



struct addr
{
char AAL,TTL,CCL; 
char PwSaveH;
char PwSaveL;
char SaveH;
char SaveL;
char TimDelay; //ritardo tra RX e TX
char WdtTimer; //Wdt timer
char NomApp[4];//nome apparato 281201 11062020
char Versione[4]; //11062020
};



bank1 union 
{
struct addr prog;  
char EEram[17]; //[16];  //281201 11062020
}Un;




# define  AAL   Un.prog.AAL  
# define  TTL   Un.prog.TTL  
# define  CCL   Un.prog.CCL  
  
# define  PwSaveH    Un.prog.PwSaveH  
# define  PwSaveL    Un.prog.PwSaveL  
# define  SaveH    Un.prog.SaveH  
# define  SaveL    Un.prog.SaveL  

# define  EEram Un.EEram  


# define  TimDelay Un.prog.TimDelay          
# define  WdtTimer Un.prog.WdtTimer          
# define  NomApp Un.prog.NomApp
# define  Versione Un.prog.Versione //11062020          

//**********unione bufferTX con i coils 081201

#if defined dat4188 || defined dat4130

struct str1  //bufferTX
{
	char liberi[26];       //
	unsigned EnWdt:1;   // 
	unsigned EWdt:1;
	unsigned WdtPup:1;   //  
	unsigned bitStatus:1;   //  220706 
	};
	
	
	//bank2 union //BufferTX unione 
	union //BufferTX unione 
	{
	struct str1 Buffer;  
	//char bank2 BuffTX[33]; //vedi tabella DAT3010 mario
	//char  BuffTX[32]; //vedi tabella DAT3140 mario
	char  BuffTX[38]; //vedi tabella DAT3140 mario per dat3140rt2

unsigned int registroF[19]; //290316

	}Un1;
	
	# define  BuffTX    Un1.BuffTX  
	# define  EnWdt  Un1.Buffer.EnWdt  
	# define  EWdt  Un1.Buffer.EWdt  
	# define  WdtPup  Un1.Buffer.WdtPup  
	# define  bitStatus  Un1.Buffer.bitStatus //220706 
	//*******

#else ifdef dat4148


bank2 struct str1  //bufferTX
{
char liberi[24];       // era 26 //040502
unsigned EnWdt:1;   // 
unsigned EWdt:1;
unsigned WdtPup:1;   //
  
unsigned ResCount1:1;   //  040607 
unsigned ResCount2:1;   //  011107 
unsigned ResCount3:1;   //  011107 
unsigned ResCount4:1;   //  011107 
unsigned ResCount:1;   //  011107 

unsigned Clear1:1;   //  040607
unsigned Clear2:1;
unsigned Clear3:1;
unsigned Clear4:1;
unsigned Clear5:1;
//unsigned Clear:1; 240316
unsigned Clear6:1;
unsigned Clear7:1;
unsigned Clear8:1;


unsigned IngDigitali:8;  //011107
unsigned IngDigitali2:4;  //011107

//unsigned Clear6:1;
//unsigned ResCount7:1;   //  011107 
//unsigned Clear7:1;

char liberi1[6];
unsigned int Cnt1;	//34,35			//011107
unsigned int Cnt2;
unsigned int Cnt3;
unsigned int Cnt4;
unsigned int Cnt0;
unsigned int Cnt5;
unsigned int Cnt6;	//
unsigned int Cnt7;	//48,49
unsigned int Cnt8; //011209 non usare e' Coil32 si usa per shiftare
unsigned int Cnt9; //011209 non usare e' Coil32 si usa per shiftare
unsigned int Cnt10; //011209 non usare e' Coil32 si usa per shiftare
};


//bank2 union //BufferTX unione 
//0..5 testata 6..50 registri 011107

bank2 union //BufferTX unione //solo per picda 8K 011107
{
bank2 struct str1 Buffer;  

//char  bank2 BuffTX[50]; //   BuffTX[50];vedi tabella DAT3140nuovo 011107
char  bank2 BuffTX[56]; //  011209
unsigned int registroF[28]; //290316
}Un1;             

# define  BuffTX    Un1.BuffTX  
# define  EnWdt  Un1.Buffer.EnWdt  
# define  EWdt  Un1.Buffer.EWdt  
# define  WdtPup  Un1.Buffer.WdtPup  
# define  ResCount  Un1.Buffer.ResCount  //040607  
# define  Clear  Un1.Buffer.Clear  //040607  

# define  Cnt1  Un1.Buffer.Cnt1  //011107

# define  Cnt0  Un1.Buffer.Cnt0  //230216 ex 10k

# define  Cnt2  Un1.Buffer.Cnt2  //011107
# define  Cnt3  Un1.Buffer.Cnt3  //011107
# define  Cnt4  Un1.Buffer.Cnt4  //011107
# define  Cnt5  Un1.Buffer.Cnt5  //011107
# define  Cnt6  Un1.Buffer.Cnt6  //011107
# define  Cnt7  Un1.Buffer.Cnt7  //011107
# define  Cnt8  Un1.Buffer.Cnt8  //230316


# define  ResCount1  Un1.Buffer.ResCount1  //011107  
# define  Clear1  Un1.Buffer.Clear1  //011107
# define  ResCount2  Un1.Buffer.ResCount2  //011107  
# define  Clear2  Un1.Buffer.Clear2  //011107
# define  ResCount3  Un1.Buffer.ResCount3  //011107  
# define  ResCount4  Un1.Buffer.ResCount4  //011107
# define  Clear3  Un1.Buffer.Clear3  //011107
# define  Clear4  Un1.Buffer.Clear4  //011107
# define  Clear5  Un1.Buffer.Clear5  //011107
# define  Clear6  Un1.Buffer.Clear6  //011107
# define  Clear7  Un1.Buffer.Clear7  //011107
# define  Clear8  Un1.Buffer.Clear8  //230316

#endif //4148



//121001////////////////////////
/* 
BuffRX e' lungo al massimo 41 byte per messaggio ReadHoldingReg 03/04 16 BYTE
 
COMANDO 03/04
AA 03 START POINTS N.ROBYTE BYTE1 BYTE2 ......   BYTE16  CRCH CRCL
1  2   3 4   5 6    7        8-9   10-11......    38 39   40   41

//************ comando 04**03 read holding register*************
//	address  comando  starting Add  n.ro punti
//	 0	 1         2-3             4-5
//       1       4         0 0             0 2
//                         0 2             0 2 
//	 address comando  n.ro byte   xx  yy  
//	 0       1         2          3-4 5-6 
//	 1       4         4              

//************ comando 06 preset single register***************
//************ comando 06
//	address  comando  registAdd        data
//	 0	 1         2-3             4-5
//       1       4         0 9             x x
//                          
//	 address comando  registAdd        data  
//	 0       1         2 3             4 5 
//	 1       4         0 9             x x 

//************ comando 0X10 preset multiple register***************
//************ comando 0x10
//	address  comando  start Addre  n.ro register    data1 data2
//	 0	 1         2-3             4-5          6-7    8-9
//       1       0x10      0 8             0-2          x x    y-y
//                          
//	 address comando  startAddress n.ro register  
//	 0       1         2 3             4 5 
//	 1       0x10      0 8             0-2 

//************ comando 0X05 force singol coil ***************
//	address  comando  coil Addre     data coils
//	 0	 1         2-3             4 - 5    
//       1       0x05      0 2             FF-00    
//                          
//	 address comando  coil address    data coil  
//	 0       1         2-3             4 - 5 
//	 1       0x05      0 2             FF  00 

//************ comando 0X15 force multiple coils  ***************
//	address  comando  coil Add  quant.coil byte count   data coils
//	 0	 1         2-3         4-5        6            7 - 8    
//       1       0x15      0 8         0 9        2            CD -01    
//                          
//	 address comando  coil add    quant.coil  
//	 0       1         2-3           4 - 5 
//	 1       0x15      0 2           0   9 


 


*/



//    nUOVE STRUTTURE E UNIONI PER rtu //////////////////////////////
/*
struct Float
{
char Lsb;
char Msb;
char Exp;
};


union    //input analogico 
	//se lo metto in Bank1 non va bene vedi es Float1.c
{
struct	Float UscI;
float UscitaInt;
}Usc;

#define UscitaInt Usc.UscitaInt 

//**************************

struct Intero
{
char Lsb;
char Msb;
};


union    //Cjc
	//se lo metto in Bank1 non va bene vedi es Float1.c
{
struct	Intero CjcI;
int Temper;
}Cjc;

#define TempInt Cjc.Temper 
#define TempIntL Cjc.CjcI.Lsb 
#define TempIntH Cjc.CjcI.Msb 

//121001//////////////////////

*/







