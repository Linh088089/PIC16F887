//QUA NHIET BAO BUZZER VA HIEN THI ALARM
#include <18F6722.h>
#DEVICE ADC=10 // KHAI BAO SD ADC
#include<stdlib.h> // THU VIEN HAM RAND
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

#DEFINE BTN0 PIN_B6
#DEFINE BTN1 PIN_F1
#DEFINE BTN2 PIN_B4
#DEFINE BTN3 PIN_B7
#DEFINE RESET PIN_G5

#define EEPROM  0 
/*
write_eeprom(EEPROM, R);
ND2 = read_eeprom(EEPROM);
*/

CONST UNSIGNED CHAR MA7DOAN[11]={0x3F,0x06,0x5B,0x4F,0x66,0x6D,0x7D,0x07,0x7F,0x6F};
//CONST UNSIGNED CHAR MA7DOAN[10]={0XC0,0XF9,0XA4,0XB0,0X99,0X92,0X82,0XF8,0X80,0X90};

//-----------------------------------------//
UNSIGNED INT8 LED[4];
UNSIGNED INT8 BUZZER[2];
unsigned int8 L7D[8];
UNSIGNED INT8 MODE=0;
UNSIGNED INT8 I=0;
UNSIGNED INT16 X;
UNSIGNED INT8 C;
INT1 S=0;
//-----------------------------------------
VOID DUNGNUT(UNSIGNED INT16 T)
{
UNSIGNED INT16 I;
FOR(I=0;I<T;I++)
{
if(S && !input(BTN0))
      {
         delay_ms(50);
            S = 0;                     
            X = 0;                   
            LED[0] = 0;
            write_expanded_outputs_32LED(LED);
            while(!input(BTN0));     
            delay_ms(50);
            return;
         
      }
if(!input(BTN1))
      {
         delay_ms(50);    
         MODE++;
         if(MODE > 2) MODE = 0; 
         C=1;
         while(!input(BTN1));  
         delay_ms(50);
       RETURN;             
      }
DELAY_MS(1);
} 
}
void main() 
{
output_low(G_ALL);

// LED ON
//OUTPUT_LOW(EXP_OUT_ENABLE_32LEDR);

//7DOAN ON
//OUTPUT_LOW(EXP_OUT_ENABLE_7DOAN);

//BUZZER ON
//OUTPUT_LOW(EXP_OUT_ENABLE_BUZZER);

//BUZZER OFF
BUZZER[0] = 0;
BUZZER[1] = 0;// ON BUZZER[1]=0B00100000;
write_expanded_outputs_BUZZER(BUZZER);
// LED OFF
LED[0]=0;
LED[1]=0;
LED[2]=0;
LED[3]=0;
write_expanded_outputs_32LED(LED);

//7DOAN OFF
L7D[0]=0;
L7D[1]=L7D[2]=L7D[3]=L7D[4]=L7D[5]=L7D[6]=L7D[7]=0;
WRITE_EXPANDED_OUTPUTS_7DOAN(L7D);

//BEGIN 
//setup_timer_0(T0_INTERNAL | T0_DIV_256);
//DELAY_MS(100);
//ND1 = read_eeprom(EEPROM);
/*SETUP_ADC(ADC_CLOCK_DIV_32);
SETUP_ADC_PORTS(AN0_TO_AN4|VSS_VDD);*/

while(TRUE)
{
IF(!INPUT(BTN0))
{
DELAY_MS(50);
S=~S;
X=0;
WHILE(!INPUT(BTN0));
DELAY_MS(50);
}
IF(!S)
{
X=0;
LED[0]=X;
WRITE_EXPANDED_OUTPUTS_32LED(LED);
}
IF(!INPUT(BTN1))
{
DELAY_MS(50);
MODE++;
IF(MODE>2) MODE=0;
C=1;
WHILE(!INPUT(BTN1));
DELAY_MS(50);
}
IF(C)
{
X=0;
LED[0]=X;
WRITE_EXPANDED_OUTPUTS_32LED(LED);
DELAY_MS(100);
C=0;
}
IF(MODE==0)// sang dan
{
FOR(I=0;I<8&&S&&!C;I++)
{
X=(X<<1)+0X01;
LED[0]=X;
write_expanded_outputs_32LED(LED);
DUNGNUT(100);
}
FOR(I=0;I<8;I++)
{
X=(X>>1);
LED[0]=X;
write_expanded_outputs_32LED(LED);
DUNGNUT(100);
}
}
IF(MODE==1)// tu trong ra ngoai
{
   for(I = 0; I < 4&&S&&!C; I++)
   {
      X |= (1 << (3 - I));
      X |= (1 << (4 + I));

      LED[0] = X;
      write_expanded_outputs_32LED(LED);
    DUNGNUT(100);
   }
   for(I = 0; I < 4&&S&&!C; I++)
   {
      X &= ~(1 << I);
      X &= ~(1 << (7 - I));
      LED[0] = X;
      write_expanded_outputs_32LED(LED);
      DUNGNUT(100);
   }
}

if(MODE == 2)// tu ngoai vao trong
{
   X = 0x00;
   for(I = 0; I < 4 && S && !C; I++)
   {
      X |= (1 << I);          
      X |= (1 << (7 - I));   
      LED[0] = X;
      write_expanded_outputs_32LED(LED);
      DUNGNUT(100);
   }
   for(I = 0; I < 4 && S && !C; I++)
   {
      X &= ~(1 << (3 - I));   
      X &= ~(1 << (4 + I));   
      LED[0] = X;
      write_expanded_outputs_32LED(LED);
      DUNGNUT(100);
   }
}

}
}

