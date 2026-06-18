#include <18F6722.h>
#fuses HS,MCLR
#use delay(clock=40MHz)

#define EXP_OUT_ENABLE        PIN_B3   //MBI_LE0
#define EXP_OUT_CLOCK         PIN_D6   //MBI_SCK
#define EXP_OUT_DO            PIN_D4   //MBI_SDI
#define G_ALL                 PIN_C5   //MBI_OE

#define NUMBER_OF_74595       4
#include <74595.c>

unsigned int8 varCode[NUMBER_OF_74595];
unsigned int8 i=0;
unsigned int32 STATUS=0;

void main() 
{
   output_low(G_ALL);

   while(TRUE)
   {
  FOR(I=0;I<8;I++)
  {
  VARCODE[0]=1<<I;
  VARCODE[3]=0X80>>I;
   write_expanded_outputs(varCode);
         delay_ms(300);
      }
  FOR(STATUS=0;STATUS<8;STATUS++)
  {
   VARCODE[1]=1<<STATUS;
   VARCODE[2]=0X80>>STATUS;
   write_expanded_outputs(varCode);
   delay_ms(300);
     }
   }
  }

