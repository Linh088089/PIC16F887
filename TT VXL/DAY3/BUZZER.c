#include <18F6722.h>
#fuses HS,MCLR
#use delay(clock=40MHz)
#define EXP_OUT_ENABLE_BUZZER       PIN_F4  
#define EXP_OUT_CLOCK         PIN_D6   
#define EXP_OUT_DO            PIN_D4  
#define G_ALL                 PIN_C5   

#define NUMBER_OF_74595_BUZZER 2
#include <74595_BUZZER.c>

unsigned int8 varCode[2];

void main() 
{
      output_low(G_ALL);
      output_low(Pin_B3);
      OUTPUT_HIGH(PIN_F4);
      while(TRUE)
      {

            varCode[1]=0b00000000;
            write_expanded_outputs_BUZZER(varCode);
            delay_ms(1000);
      
            varCode[1]=0b00100000;       //Buzzer ON        
            write_expanded_outputs_BUZZER(varCode);
            delay_ms(500);
            
            
      }
}
