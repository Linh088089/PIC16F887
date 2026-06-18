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
unsigned int8 I=0, J=0;
unsigned int8 LED0=0;
unsigned int8 LED1=0;
unsigned int8 LED2=0;
unsigned int8 LED3=0;
UNSIGNED INT8 S=0;

void main() 
{
   output_low(G_ALL);

   while(TRUE)
   {
      for(I=0; I<8; I++)
      {
         LED0 = (LED0 << 1) + 0x01;  
         LED1 = (LED1 >> 1) + 0x80;   
         varCode[0] = LED0;
         varCode[3] = LED1;
         write_expanded_outputs(varCode);
         delay_ms(100);
      }
         
      for(J=0; J<8; J++)
      {
         LED2 = (LED2 << 1) + 0x01;
         LED3 = (LED3 >> 1) + 0x80;
         varCode[1] = LED2;
         varCode[2] = LED3;
         varCode[0] = LED0;
         varCode[3] = LED1;
         write_expanded_outputs(varCode);
         delay_ms(100);
      }
      
      for(J=0; J<8; J++)
      {
         LED2 = (LED2 >> 1);  
         LED3 = (LED3 << 1);  
          varCode[0] = LED0;
         varCode[3] = LED1;
         varCode[1] = LED2;
         varCode[2] = LED3;
         write_expanded_outputs(varCode);
         delay_ms(100);
      }
      
        for(I=0; I<8; I++)
      {
         LED0 = (LED0 >> 1);  
         LED1 = (LED1 << 1);   
         varCode[0] = LED0;
         varCode[3] = LED1;
         varCode[1] = LED2;
         varCode[2] = LED3;
         write_expanded_outputs(varCode);
         delay_ms(100);
      }
      
     //SANG
     FOR(I=0;I<3;I++)
     {
         varCode[0] = 0XFF;
         varCode[3] = 0XFF;
         varCode[1] = 0XFF;
         varCode[2] = 0XFF;
         write_expanded_outputs(varCode);
         delay_ms(100);
         //TAT
         varCode[0] = 0;
         varCode[3] = 0;
         varCode[1] = 0;
         varCode[2] = 0;
         write_expanded_outputs(varCode);
         delay_ms(100);
     }
     VARCODE[1]=0X02;
     OUTPUT_HIGH(varCode);
      delay_ms(100);
   }
}

