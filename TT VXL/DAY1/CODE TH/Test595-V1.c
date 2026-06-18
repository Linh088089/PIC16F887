#include <18F6722.h>
#fuses HS, MCLR
#use delay(clock=40000000)

#define EXP_OUT_ENABLE_32LEDR  PIN_B3  
#define EXP_OUT_CLOCK          PIN_D6  
#define EXP_OUT_DO             PIN_D4  
#define G_ALL                  PIN_C5  

#define NUMBER_OF_74595_32LEDR 4
#include <74595_32LEDR.c>

void main() {
   output_low(G_ALL);  

   while(TRUE) {
      OUTPUT_32LEDR_4BYTE(0XF0,0XF0,0XF0,0XF0);   
      delay_ms(300);

      OUTPUT_32LEDR_4BYTE(0,0,0,0);  
      delay_ms(300);
   }
}

