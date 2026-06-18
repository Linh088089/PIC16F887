
#include <18F6722.h>
#fuses HS, MCLR
#use delay(clock=40000000)

#define EXP_OUT_ENABLE_32LEDR  PIN_B3  
#define EXP_OUT_CLOCK          PIN_D6  
#define EXP_OUT_DO             PIN_D4  
#define G_ALL                  PIN_C5  

#define NUMBER_OF_74595_32LEDR 4
#include <74595_32LEDR.c>
UNSIGNED INT32 LED;
UNSIGNED INT8 I=0;
UNSIGNED INT16 LT=0;
UNSIGNED INT16 LP=0;
void main() {
   output_low(G_ALL);  
   while(TRUE)
   {
   //SANG
   FOR(I=0;I<16;I++)
   {
   LT=(LT<<1)+0X0001;
   LP=(LP>>1)+0X8000;
   OUTPUT_32LEDR_2WORD(LP,LT);
   DELAY_MS(300);
   }
   //TAT
    FOR(I=0;I<16;I++)
   {
   LT=(LT<<1);
   LP=(LP>>1);
   OUTPUT_32LEDR_2WORD(LT,LP);
   DELAY_MS(300);
   }
   }
}

