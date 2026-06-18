#include <18F6722.h>
#include<stdlib.h>
#fuses HS,MCLR
#use delay(clock=40MHz)

#define EXP_OUT_ENABLE_7DOAN  PIN_F6  
#define EXP_OUT_ENABLE_32LED  PIN_B3   
#define EXP_OUT_ENABLE_32LEDR  PIN_B3   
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

CONST UNSIGNED CHAR MA7DOAN[11]={0x3F,0x06,0x5B,0x4F,0x66,0x6D,0x7D,0x07,0x7F,0x6F};
//CONST UNSIGNED CHAR MA7DOAN[10]={0XC0,0XF9,0XA4,0XB0,0X99,0X92,0X82,0XF8,0X80,0X90};
//-----------------------------------------//
UNSIGNED INT8 LED[4];
UNSIGNED INT8 BUZZER[2];
unsigned int8 L7D[8];
UNSIGNED INT16 C1=0;
UNSIGNED INT16 C2=0;
unsigned int8 I=0;
UNSIGNED INT8 MODE=3;
UNSIGNED INT32 X;
INT1 S=1;
UNSIGNED INT8 R;
//-----------------------------------------
void main() 
{
output_low(G_ALL);

// LED ON
//OUTPUT_LOW(EXP_OUT_ENABLE_32LEDR);

//7DOAN ON
OUTPUT_LOW(EXP_OUT_ENABLE_7DOAN);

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
/*L7D[0]=0;
L7D[1]=L7D[2]=L7D[3]=L7D[4]=L7D[5]=L7D[6]=L7D[7]=0;
WRITE_EXPANDED_OUTPUTS_7DOAN(L7D);*/

/*L7D[0]=L7D[1]=L7D[2]=L7D[3]=L7D[4]=L7D[5]=L7D[6]=L7D[7]=0;
WRITE_EXPANDED_OUTPUTS_7DOAN(L7D);*/
//BEGIN
R = read_eeprom(EEPROM); 
SRAND(R);

L7D[0]=MA7DOAN[R%10];
L7D[1]=MA7DOAN[R/10];
write_expanded_outputs_7DOAN(L7D);
delay_ms(500);
while(TRUE)
{
R=RAND()%100;
//-----------------------------------------//

//-----------------------------------------//
L7D[0]=MA7DOAN[R%10];
L7D[1]=MA7DOAN[R/10];
WRITE_EXPANDED_OUTPUTS_7DOAN(L7D);
DELAY_MS(300);

write_eeprom(EEPROM, R);
DELAY_MS(500);
}
}

