#include <18F6722.h>
#DEVICE ADC=10
#include<stdlib.h>
#fuses HS,MCLR
#use delay(clock=40MHz)

#define EXP_OUT_ENABLE_7DOAN  PIN_F6  
#define EXP_OUT_ENABLE_32LED  PIN_B3   
#define EXP_OUT_ENABLE_32LEDR PIN_B3   
#define EXP_OUT_ENABLE_BUZZER PIN_F4   
#define EXP_OUT_CLOCK         PIN_D6   
#define EXP_OUT_DO            PIN_D4   
#define G_ALL                 PIN_C5 

#define NUMBER_OF_74595_32LED 4
#include <74595_32LED.c>

#define NUMBER_OF_74595_32LEDR 4
#include <74595_32LEDR.c>

#define NUMBER_OF_74595_BUZZER 2
#include <74595_BUZZER.c>

#define NUMBER_OF_74595_7DOAN 8
#include <74595_7DOAN.c>

CONST UNSIGNED CHAR MA7DOAN[11]={0x3F,0x06,0x5B,0x4F,0x66,0x6D,0x7D,0x07,0x7F,0x6F};

UNSIGNED INT8 LED[4];
UNSIGNED INT8 BUZZER[2];
UNSIGNED INT8 L7D[8];
UNSIGNED INT32 ND1, ND2;
UNSIGNED INT8 BLINKA = 0;
UNSIGNED INT8 BLINKB = 0;

void main() 
{
   output_low(G_ALL);

   OUTPUT_LOW(EXP_OUT_ENABLE_32LED);
   OUTPUT_LOW(EXP_OUT_ENABLE_7DOAN);
   OUTPUT_LOW(EXP_OUT_ENABLE_BUZZER);

   SETUP_ADC(ADC_CLOCK_INTERNAL);
   SETUP_ADC_PORTS(AN0_TO_AN4 | VSS_VDD);

   while(TRUE)
   {
      // Ð?c c?m bi?n LM35A
      SET_ADC_CHANNEL(0);
      DELAY_US(100);
      ND1 = READ_ADC()/2.046;
      L7D[0] = MA7DOAN[ND1%10];
      L7D[1] = MA7DOAN[ND1/10];

      // Ð?c c?m bi?n LM35B
      SET_ADC_CHANNEL(4);
      DELAY_US(100);
      ND2 = READ_ADC()/2.046;
      L7D[6] = MA7DOAN[ND2%10];
      L7D[7] = MA7DOAN[ND2/10];

      // C?m bi?n A
      if(ND1 > 30) 
      {
         BLINKA = !BLINKA;
         if(!BLINKA) 
         {
            L7D[0] = 0;
            L7D[1] = 0;
         }
         BUZZER[1]=0B00100000;
         write_expanded_outputs_BUZZER(BUZZER);
         LED[0]=0x01;
      } 
      else 
      {
         // Không nh?p nháy
         BLINKA = 1; // d?m b?o l?n sau sáng ngay
           }

      // C?m bi?n B
      if(ND2 > 30) {
         BLINKB = !BLINKB;
         if(!BLINKB) {
            L7D[6] = 0;
            L7D[7] = 0;
         }
         BUZZER[1]=0B00100000;
         write_expanded_outputs_BUZZER(BUZZER);
         LED[1]=0x02;
      } 
      else {
         BLINKB = 1;
      }

      // N?u c? hai d?u du?i ngu?ng
      if(ND1 <= 30 && ND2 <= 30) {
         BUZZER[0]=0;
         BUZZER[1]=0;
         write_expanded_outputs_BUZZER(BUZZER);
         LED[0]=0;
         LED[1]=0;
         LED[2]=0;
         LED[3]=0;
      }

      write_expanded_outputs_32LED(LED);
      WRITE_EXPANDED_OUTPUTS_7DOAN(L7D);
      DELAY_MS(300);
   }
}

