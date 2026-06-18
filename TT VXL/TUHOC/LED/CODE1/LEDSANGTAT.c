
#include <18F6722.h>
#fuses HS, MCLR
#use delay(clock=40000000)

#define EXP_OUT_ENABLE_32LEDR  PIN_B3  
#define EXP_OUT_CLOCK          PIN_D6  
#define EXP_OUT_DO             PIN_D4  
#define G_ALL                  PIN_C5  

#define NUMBER_OF_74595_32LEDR 4
#include <74595_32LEDR.c>

void led_chop_tat(UNSIGNED INT16 dl)
{
OUTPUT_32LEDR_1DW(0x00000000);   delay_ms(dl);  
OUTPUT_32LEDR_1DW(0xffffffff);  
delay_ms(dl);
}

void main() {
   output_low(G_ALL);  

   while(TRUE)
   {
    led_chop_tat(100);
   }
}

