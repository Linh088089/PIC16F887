#include <18F6722.h>
#fuses HS,MCLR
#use delay(clock=40MHz)

#define EXP_OUT_ENABLE_7DOAN  PIN_F6  
#define EXP_OUT_ENABLE_32LED  PIN_B3   
#define EXP_OUT_ENABLE_BUZZER PIN_F4   
#define EXP_OUT_CLOCK         PIN_D6   
#define EXP_OUT_DO            PIN_D4   
#define G_ALL                 PIN_C5 

#define NUMBER_OF_74595_32LED 4
#include <74595_32LED.c>

#define NUMBER_OF_74595_BUZZER 2
#include <74595_BUZZER.c>

#define NUMBER_OF_74595_7DOAN 8
#include <74595_7DOAN.c>

CONST UNSIGNED CHAR MA7DOAN[10]={0x3F,0x06,0x5B,0x4F,0x66,0x6D,0x7D,0x07,0x7F,0x6F};
//CONST UNSIGNED CHAR MA7DOAN[10]={0XC0,0XF9,0XA4,0XB0,0X99,0X92,0X82,0XF8,0X80,0X90};

UNSIGNED INT8 LED[4];
UNSIGNED INT8 BUZZER[2];
unsigned int8 LDOAN[8];
unsigned int8 I=0;
UNSIGNED INT32 S=0;

void main() 
{
    output_low(G_ALL);
    output_HIGH(PIN_B3);
    output_LOW(PIN_F4);
    OUTPUT_HIGH(PIN_F6);

    while(TRUE)
    {
 
   FOR(I=1;I<33;I++)
 {

 LDOAN[0]=MA7DOAN[I%10];
 LDOAN[1]=MA7DOAN[I/10];
 LDOAN[7]=0x38;
 LDOAN[6]=0x30;
 LDOAN[5]=0x37;
 LDOAN[4]=0x76;
 
 S=(S<<1)+0X01;
 LED[0]=S>>0;
 LED[1]=S>>8;
 LED[2]=S>>16;
 LED[3]=S>>24;
 
 write_expanded_outputs_32LED(LED);
 WRITE_EXPANDED_OUTPUTS_7DOAN(LDOAN);
 DELAY_MS(300);
  
 IF(S==0XFFFFFFFF)
 {
 S=0;
 }
 }
 }

}

