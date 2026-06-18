#include <18F6722.h>
#fuses HS,MCLR
#use delay(clock=40MHz)

#define EXP_OUT_ENABLE_7DOAN  PIN_F6  
#define EXP_OUT_ENABLE_32LED  PIN_B3   
#define EXP_OUT_ENABLE_BUZZER PIN_F4   
#define EXP_OUT_CLOCK         PIN_D6   
#define EXP_OUT_DO            PIN_D4   
#define G_ALL                 PIN_C5 

#define NUMBER_OF_74595_7DOAN 8
#include <74595_7DOAN.c>

CONST UNSIGNED CHAR MA7DOAN[10]={0x3F,0x06,0x5B,0x4F,0x66,0x6D,0x7D,0x07,0x7F,0x6F};
//CONST UNSIGNED CHAR MA7DOAN[10]={0XC0,0XF9,0XA4,0XB0,0X99,0X92,0X82,0XF8,0X80,0X90};

unsigned int8 varCode[8];
unsigned int8 I=0;

void main() 
{
    output_low(G_ALL);
    output_LOW(PIN_B3);
    output_LOW(PIN_F4);
    OUTPUT_HIGH(PIN_F6);

    while(TRUE)
    {
    FOR(I=0;I<11;I++)
    {
    VARCODE[0]=MA7DOAN[I%10];
    VARCODE[1]=MA7DOAN[I/10];
    write_expanded_outputs_7DOAN(VARCODE);
    DELAY_MS(300);
    }

   }
}

