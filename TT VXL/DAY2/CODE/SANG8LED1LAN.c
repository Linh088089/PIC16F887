#include <18F6722.h>
#fuses HS,MCLR
#use delay(clock=40MHz)

#define EXP_OUT_ENABLE  PIN_B3   //MBI_LE0
#define EXP_OUT_CLOCK   PIN_D6   //MBI_SCK
#define EXP_OUT_DO      PIN_D4   //MBI_SDI
#define G_ALL           PIN_C5   //MBI_OE

#define NUMBER_OF_74595 4
#include <74595.c>

unsigned int8 varCode[NUMBER_OF_74595];
unsigned int32 S=0;  
unsigned int8 I=0;

void main() 
{
   output_low(G_ALL);

   while(TRUE)
   {
      FOR(I=0;I<4;I++)
      {
      S=(S<<8)+0XFF;
      VARCODE[0]=S>>0;
      VARCODE[1]=S>>8;
      VARCODE[2]=S>>16;
      VARCODE[3]=S>>24;
      write_expanded_outputs(varCode);
      delay_ms(100);
      }
      FOR(I=0;I<4;I++)
      {
      S=S>>8;
        VARCODE[0]=S>>0;
      VARCODE[1]=S>>8;
      VARCODE[2]=S>>16;
      VARCODE[3]=S>>24;
      write_expanded_outputs(varCode);
      delay_ms(100);
      }
   }
}

