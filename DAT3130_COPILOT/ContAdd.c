
#define BYTE unsigned char
#define WORD unsigned int

BYTE ContrAdd (BYTE Comm, int Min, int Max)

{


//if(Debuga==1)
//	return 1;

/*
DAT8188    dat4188
Dat8148    dat4148
DAT8130     dat4130



*/
//#if defined dat4130 && defined dat4188  //8130
#if defined dat4130   //8130

	const    WORD  Add[] = 
	{
	1,2,3,4,5,6,7,9,10,11,12,13  //11062020
 
	};


	 const  WORD  Add1[] = 
	{
	4,5,6,7,
	8,9,10,11,
	12,13,14,15,
	16,17,18,19,
	32,33,34

	};
#endif //8130

//#if defined dat4148 && !defined dat4130 && !defined dat4188 //8148
#if defined dat4148 //8148

	const    WORD  Add[] = 
	{
	0,1,2,3,4,5,6,7,8,9,11,12,13,14,15,16,17,18,19,20,21 //11062020
	};


	 const  WORD  Add1[] =
	{
	0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,
	32,33,34,35,36,37,38,39,40,
	41,42,43,44,45,46,47,
	48,49,50,51,52,53,54,55,
	56,57,58,59,60,61,62,63
	};


#endif //

//#if defined dat4188 && !defined dat4130 && !defined dat4148 //8188
#if defined dat4188  //8188

	const    WORD  Add[] = 
	{
	1,2,3,4,5,6,7,9,10,11,12,13 //11062020
	};


	 const  WORD  Add1[] = 
	{
	16,17,18,19,20,21,22,23,
	32,33,34,35,				//aggiunto bit status
	80,81,82,83,84,85,86,87,
	88,89,90,91,92,93,94,95	
	};
#endif //



BYTE A;
int  Y,I;
//*************

WORD* p;
WORD Temp;
if (Comm==6 || Comm==0x10 ) //comando6 e 0x10  dat3130 R/W
{
	p=Add;
	Temp=sizeof(Add)/sizeof(WORD);
}
if (Comm==5 || Comm==0x0f ) //comando6 e 0x10  dat3130 R/W
{
	p=Add1;
	Temp=sizeof(Add1)/sizeof(WORD);
}
//Y=*(p+4);

for(Y=Min;Y<=Max;Y++)
	{
		
	//I=sizeof(Add1)/sizeof(WORD);
		A=0;
		for (I=0;I<(Temp);I++)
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