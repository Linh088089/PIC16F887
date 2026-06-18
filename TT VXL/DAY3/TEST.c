#include <18F6722.h>
#fuses HS,MCLR
#use delay(clock=40MHz)

#define EXP_OUT_ENABLE_32LED  PIN_B3   
#define EXP_OUT_ENABLE_BUZZER PIN_F4   
#define EXP_OUT_CLOCK         PIN_D6   
#define EXP_OUT_DO            PIN_D4   
#define G_ALL                 PIN_C5 

#define NUMBER_OF_74595_32LED 4
#include <74595_32LED.c>

#define NUMBER_OF_74595_BUZZER 2
#include <74595_BUZZER.c>

unsigned int8 varCode[4];
unsigned int8 varCode1[2];
unsigned int8 I = 0;
unsigned int32 S = 0;

VOID MAIN()
{


}

