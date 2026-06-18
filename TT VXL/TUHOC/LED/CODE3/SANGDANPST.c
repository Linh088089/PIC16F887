
#include <18F6722.h>
#fuses HS, MCLR
#use delay(clock=40000000)

#define EXP_OUT_ENABLE_32LEDR  PIN_B3  
#define EXP_OUT_CLOCK          PIN_D6  
#define EXP_OUT_DO             PIN_D4  
#define G_ALL                  PIN_C5  

#define NUMBER_OF_74595_32LEDR 4
#include <74595_32LEDR.c>
UNSIGNED INT32 LED=0;
UNSIGNED INT8 I=0;
void main() {
   output_low(G_ALL);  
   while(TRUE)
   {
   FOR(I=0;I<32;I++)
   {
   LED=(LED<<1)+0X00000001;
   OUTPUT_32LEDR_1DW(LED);
   DELAY_MS(300);
   }
   FOR(I=0;I<32;I++)
   {
   LED=LED<<1;
   OUTPUT_32LEDR_1DW(LED);
   DELAY_MS(300);
   }
   }
}

