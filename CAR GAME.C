#include<LPC21xx.h>
unsigned char x=0x83;
unsigned char y=0xc7;
unsigned char z=0x8b;
unsigned char p=0xcf;
char a=0x80;
int count=0;

#define LCD 0xff

#define RS  1<<8

#define E   1<<9

void LCD_INIT(void);

void LCD_CMD(unsigned char);

void LCD_DATA(unsigned char);

void LCD_CGRAM(void);
void LCD_STRING(unsigned char* );
void LCD_INTEGER(int );

  

unsigned char cgram_lut[]={0x00,0x00,0x0f,0x11,0x11,0x0f,0x00,0x00,0x00,0x0e,0x1b,0x1f,0x1f,0x00,0x00,0x00};

void delay(int ms)

{

int i;

for(;ms>0;ms--)

for(i=12000;i>0;i--);

}
void ext_int0()__irq
{
EXTINT=1<<0;
if(a!=0xc0)
{
a=0xc0;
}

VICVectAddr=0;
}
void ext_int1()__irq
{
EXTINT=1<<1;
if(a!=0x80)
{
a=0x80;
}
VICVectAddr=0;
}
int main()
	 {
	 
	  LCD_INIT();
	  
	  LCD_CGRAM();
	  
	  PINSEL1=1<<0;
	  PINSEL0=0x20000000;
	  VICIntSelect=0;
	  VICVectCntl0|=(0x20)|14;
	  VICVectAddr0=	(unsigned long)  ext_int0;
	   VICVectCntl1|=(0x20)|15;
	  VICVectAddr1=	(unsigned long)  ext_int1;
	  EXTMODE=0x03;
	  EXTPOLAR=0x00;
	  VICIntEnable=1<<14|1<<15;
	 
	  
	  while(1)
	  {
	  LCD_CMD(a);
	  LCD_DATA(1);
	   
		  LCD_CMD(x);
		  LCD_DATA(0);
		  LCD_CMD(y);
		  LCD_DATA(0);
		  LCD_CMD(z);
		  LCD_DATA(0);
		  LCD_CMD(p);
		  LCD_DATA(0);
		  if(a==0x80)
		  {
		  if(y==0xc0||p==0xc0)
		  count++;
		  }
		  if(a==0xc0)
		  {
		  if(x==0x80||z==0x80)
		  count++;
		  }
		  if(a==x||a==z) 
		  {
		  LCD_CMD(0x01);
		  LCD_STRING("game over!");
		  LCD_CMD(0xc0);
		  LCD_STRING("SCORE:");
		  LCD_CMD(0xc6);
		  LCD_INTEGER(count);
		  break;

		  }
		   if(a==y||a==p)
		   {
		    LCD_CMD(0x01);
		  LCD_STRING("game over!");
		  LCD_CMD(0xc0);
		  LCD_STRING("SCORE:");
		  LCD_CMD(0xc6);
		  LCD_INTEGER(count);
		  break;
		   }
	  if(x==0x80)
		  x=0x8f;
		  else
		  x--;
		  if(y==0xc0)
		  y=0xcf;
		  else
		  y--;
		  if(z==0x80)
		  z=0x8f;
		  else
		  z--;
		  if(p==0xc0)
		  p=0xcf;
		  else
		  p--	;
		  delay(1000);
		  LCD_CMD(0x01);
	 } 
	 }
	  

	 
 void LCD_INIT(void)

 {

	  IODIR0=LCD|RS|E;

	  LCD_CMD(0x01);

	  LCD_CMD(0x02);

	  LCD_CMD(0x0c);

	  LCD_CMD(0x38);

	  LCD_CMD(0x80);

	                    

 }

 void LCD_CMD(unsigned char s)

 {

  IOCLR0=LCD;

  IOSET0=s;

  IOCLR0=RS;

  IOSET0=E;
 delay(2);

  IOCLR0=E;

  }

  void LCD_DATA(unsigned char s)

  {

  IOCLR0=LCD;

  IOSET0=s;

  IOSET0=RS;

  IOSET0=E;

  delay(2);

  IOCLR0=E;

  }

  void LCD_CGRAM(void)

  {

  int i=0;

  LCD_CMD(0x40);

   for(i=0;i<16;i++)

   LCD_DATA(cgram_lut[i]);


  }

	void LCD_STRING(unsigned char* s)

		{

		int pos=0;

		while(*s)

		{

		LCD_DATA(*s++);

		pos++;

		if(pos==15)

		LCD_CMD(0x40);

		}

		}   
 void LCD_INTEGER(int n)


{


unsigned char a[5];


int i=0;


if(n==0)  


{




LCD_DATA('0');


}


else


{


if(n<0)


{


LCD_DATA('-');


n=-n;


}


while(n>0)


{


 a[i++]=n%10;


 n=n/10;


}


for(i=i-1;i>=0;i--)

LCD_DATA(a[i]+48);

}

}


 
