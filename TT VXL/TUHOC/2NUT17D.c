#include <18F6722.h>
#DEVICE ADC=10
#fuses HS, MCLR
#use delay(clock=40MHz)

#define EXP_OUT_ENABLE_32LED  PIN_B3 
#define EXP_OUT_ENABLE_32LEDR PIN_B3
#define EXP_OUT_ENABLE_7DOAN  PIN_F6
#define EXP_OUT_CLOCK PIN_D6
#define EXP_OUT_DO PIN_D4
#define G_ALL PIN_C5

#define NUMBER_OF_74595_32LED 4
#include <74595_32LED.c>

#define NUMBER_OF_74595_32LEDR 4
#include <74595_32LEDR.c>

#define NUMBER_OF_74595_7DOAN 8
#include <74595_7DOAN.c>

#define EEPROM  0 

#DEFINE BTN0 PIN_B6  
#DEFINE BTN1 PIN_F1  

CONST UNSIGNED CHAR MA7DOAN[11]={0x3F,0x06,0x5B,0x4F,0x66,0x6D,0x7D,0x07,0x7F,0x6F};

//--------------------------------------------------
UNSIGNED INT8 LED[4];
unsigned int8 L7D[8];
INT1 S = 0;        
UNSIGNED INT8 MODE = 0;
UNSIGNED INT8 I = 0;
UNSIGNED INT32 X = 0;
INT1 C = 0; 

//--------------------------------------------------
//--------------------------------------------------
void DUNGNUT(unsigned int16 T)
{
   unsigned int16 I;
   for(I = 0; I < T; I++)
   {
      if(!input(BTN0))
      {
         S = 0; 
         L7D[0]=0;
L7D[1]=L7D[2]=L7D[3]=L7D[4]=L7D[5]=L7D[6]=L7D[7]=0;
WRITE_EXPANDED_OUTPUTS_7DOAN(L7D);
delay_ms(300);
         return;
      }
      if(!input(BTN1))
      {
         delay_ms(50);    
         MODE++;
         if(MODE > 1) MODE = 0;
         C = 1;
         while(!input(BTN1));
         delay_ms(50);
         return;
      }
      delay_ms(1);
   }
}
void main()
{
   output_low(G_ALL);
LED[0]=0;
LED[1]=0;
LED[2]=0;
LED[3]=0;
write_expanded_outputs_32LED(LED);
L7D[0]=0;
L7D[1]=L7D[2]=L7D[3]=L7D[4]=L7D[5]=L7D[6]=L7D[7]=0;
WRITE_EXPANDED_OUTPUTS_7DOAN(L7D);

MODE = read_eeprom(EEPROM);
if(MODE > 1) MODE = 0; 
L7D[0] = MA7DOAN[MODE];
WRITE_EXPANDED_OUTPUTS_7DOAN(L7D);
DELAY_MS(300);
SETUP_TIMER_2(T2_DIV_BY_16,249,1);//T=0.4MS
SET_TIMER2(0);
SETUP_CCP1(CCP_OFF);
OUTPUT_LOW(PIN_C2);
SETUP_CCP2(CCP_OFF);
OUTPUT_LOW(PIN_C1);
   while(TRUE)
   {
      if(!input(BTN0))
      {
         delay_ms(50);
         S = ~S; 
         X=0;
         while(!input(BTN0));
         delay_ms(50);
      }
      if(!S)
      {
         X = 0;
            L7D[0]=0x00;
      WRITE_EXPANDED_OUTPUTS_7DOAN(L7D);
         OUTPUT_32LEDR_1DW(X);
      }
      ELSE
      {
         L7D[0]=MA7DOAN[MODE];
      WRITE_EXPANDED_OUTPUTS_7DOAN(L7D);
      if(!input(BTN1))
      {
         delay_ms(50);
         MODE++;
         if(MODE > 1) MODE = 0;
          C= 1;
         while(!input(BTN1));
         delay_ms(50);
      }
      if(C)
      {
         X = 0;
         OUTPUT_32LEDR_1DW(X); 
         delay_ms(300);         
         C = 0;     
      }
      if(MODE == 0)
      {
         for(I = 0; I < 32 && S && !C; I++)
         {
            X = (X << 1) + 0x000001;
            OUTPUT_32LEDR_1DW(X);
          DUNGNUT(200);
         }

         for(I = 0; I < 32 && S && !C; I++)
         {
            X = X << 1;
            OUTPUT_32LEDR_1DW(X);
          DUNGNUT(200);
         }
      }
      else if(MODE == 1)
      {
         unsigned int16 LT = 0, LP = 0;
         for(I = 0; I < 16 && S && !C; I++)
         {
            LT = (LT << 1) + 0x0001;
            LP = (LP >> 1) + 0x8000;
            OUTPUT_32LEDR_2WORD(LT, LP);
            DUNGNUT(200);
         }
         for(I = 0; I < 16 && S && !C; I++)
         {
            LT = (LT << 1);
            LP = (LP >> 1);
            OUTPUT_32LEDR_2WORD(LT, LP);
            DUNGNUT(200);
         }
      }
      }
   
      write_eeprom(EEPROM, MODE);
      DELAY_MS(300);
   }
}

