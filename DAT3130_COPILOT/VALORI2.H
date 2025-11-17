//come valori1.h ma con la struttura e l'unione dichiarata esterna
//viene chiamato solo da comuni.c e da eeram.c

#include <pic.h>

#define	PORTBIT(adr, bit)	((unsigned)(&adr)*8+(bit))
static bit	csAD  @	PORTBIT(PORTB, 2);
static bit	resAD @	PORTBIT(PORTB, 4);
//static bit	sclk @	PORTBIT(PORTB, 6);
//static bit	sdata @	PORTBIT(PORTB, 5);

static bit	sclk @	PORTBIT(PORTB, 2); //170607
static bit	sdata @	PORTBIT(PORTB, 3); //170607

static bit      portb0    @     PORTBIT(PORTB, 0);
static bit      portb1    @     PORTBIT(PORTB, 1);//100301
//static bit      Cimp      @     PORTBIT(PORTB, 7);
#ifdef dat4188
static bit      Cimp      @     PORTBIT(LATB, 4);  //081015
#endif
#ifdef dat4130
static bit      Cimp      @     PORTBIT(LATC, 4);  //081015
#endif
#ifdef dat4148
static bit      Cimp      @     PORTBIT(LATC, 4);  //250917
#endif


#define	IOBIT_B(adr, bit)	((unsigned)(&adr)*8+(bit))
//static bit	dir_sclk  @	IOBIT_B(TRISB, 6);
//static bit	dir_sdata @	IOBIT_B(TRISB, 5);

static bit	dir_sclk  @	IOBIT_B(TRISB, 2); //180607
static bit	dir_sdata @	IOBIT_B(TRISB, 3);//180607


//portac++++++++++++++++++
static bit	portc0	@ 	PORTBIT(PORTC, 0);
static bit	portc1  @	PORTBIT(PORTC, 1);
static bit	portc2  @	PORTBIT(PORTC, 2);
//fine portac+++++++++++++++++++++++++


//portaa++++++++++++++++++
static bit	porta0	@ 	PORTBIT(PORTA, 0);
static bit	porta1  @	PORTBIT(PORTA, 1);
static bit	porta4  @	PORTBIT(PORTA, 4);
//fine portaa+++++++++++++++++++++++++



/***************			//  Addr EEram

# define AAH  		EEram[0]       // ADDRESS HIGH
# define AAL  		EEram[1]       // ADDRESS LOW
# define TTH  		EEram[2]       // INPUT RANGE HIGH
# define TTL  		EEram[3]       // INPUT RANGE LOW
//# define F_MIS 		EEram[4]       // INPUT RANGE PER ORA F_MIS=TT
# define CCH  		EEram[4]       // BAUD RATE HIGH
# define CCL  		EEram[5]       // BAUD RATE LOW
# define FFH	  	EEram[6]       //STATUS CODE
# define FFL	  	EEram[7]       //STATUS CODE

*********************/

/*

extern struct addr
{
char AAH,AAL,TTH,TTL,CCH,CCL,FFH,FFL; 
char PwSaveH,PwSaveL,SaveH,SaveL;
unsigned EnAl :1;  //vari flag opzioni usati per ora =0
unsigned dummy:7;
char ModName[4];   //buffer Module Name  vedi es: ~@AAO 
};


extern bank1 union 
{
struct addr prog;  
char EEram[17];
}Un;
*/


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



# define  AAH   Un.prog.AAH  
# define  AAL   Un.prog.AAL  
# define  TTH   Un.prog.TTH  
# define  TTL   Un.prog.TTL  
# define  CCH   Un.prog.CCH  
# define  CCL   Un.prog.CCL  
# define  FFH   Un.prog.FFH
# define  FFL   Un.prog.FFL  

# define  PwSaveH   Un.prog.PwSaveH  
# define  PwSaveL   Un.prog.PwSaveL  
# define  SaveL   Un.prog.SaveL  
# define  SaveH   Un.prog.SaveH  

  

# define  EEram Un.EEram  


# define  ModName Un.prog.ModName          




















