#include <18F6722.H>
#DEVICE ADC=10
#include <STDLIB.H>
#FUSES HS, MCLR
#USE DELAY(CLOCK=40MHZ)
#define EXP_OUT_ENABLE_32LED   PIN_B3 
#define EXP_OUT_ENABLE_7DOAN   PIN_F6 
#define EXP_OUT_ENABLE_BUZZER  PIN_F4  
#define EXP_OUT_CLOCK          PIN_D6   
#define EXP_OUT_DO             PIN_D4   
#define G_ALL                  PIN_C5 
#define MOTOR_PIN              PIN_C2
#define BTN0                   PIN_B6
#define NUMBER_OF_74595_7DOAN  8
#include <74595_7DOAN.C>
#define NUMBER_OF_74595_BUZZER 2
#include <74595_BUZZER.C>
#define NUMBER_OF_74595_32LED  4
#include <74595_32LED.C>
CONST UNSIGNED CHAR MA7DOAN[16] = {
   0X3F,0X06,0X5B,0X4F,0X66,0X6D,0X7D,0X07,0X7F,0X6F,
   0X79, 
   0X3D, 
   0X3F, 
   0X40  
};
UNSIGNED INT8 LED[4];
UNSIGNED INT8 BUZZER[2];
UNSIGNED INT8 L7D[8];
UNSIGNED INT8 MODE = 0;
UNSIGNED INT16 REACTION_TIME = 0;
UNSIGNED INT16 DELAY_RANDOM = 0;
UNSIGNED INT16 PWM_VALUE = 0;
VOID HIEN_SO(UNSIGNED INT8 CHUC, UNSIGNED INT8 DONVI) {
   L7D[1] = MA7DOAN[CHUC];
   L7D[0] = MA7DOAN[DONVI];
   WRITE_EXPANDED_OUTPUTS_7DOAN(L7D);
}
VOID HIEN_CHU(CHAR C1, CHAR C2) {
   SWITCH(C1) {
      CASE 'E': L7D[1] = MA7DOAN[10]; BREAK;
      CASE 'G': L7D[1] = MA7DOAN[11]; BREAK;
      CASE '-': L7D[1] = MA7DOAN[13]; BREAK;
      DEFAULT:  L7D[1] = 0; BREAK;
   }
   SWITCH(C2) {
      CASE 'E': L7D[0] = MA7DOAN[10]; BREAK;
      CASE 'O': L7D[0] = MA7DOAN[12]; BREAK;
      CASE '-': L7D[0] = MA7DOAN[13]; BREAK;
      DEFAULT:  L7D[0] = 0; BREAK;
   }
   WRITE_EXPANDED_OUTPUTS_7DOAN(L7D);
}
VOID MAIN() {
   UNSIGNED INT16 T = 0;
   OUTPUT_LOW(G_ALL);
   BUZZER[0] = 0;
   BUZZER[1] = 0;
   WRITE_EXPANDED_OUTPUTS_BUZZER(BUZZER);
   LED[0]=0;
   LED[1]=0;
   LED[2]=0;
   LED[3]=0;
   WRITE_EXPANDED_OUTPUTS_32LED(LED);
   FOR(INT I=0; I<8; I++) L7D[I]=0;
   WRITE_EXPANDED_OUTPUTS_7DOAN(L7D);
   HIEN_SO(0,0);
   SRAND(GET_TIMER0());
   SETUP_TIMER_2(T2_DIV_BY_16, 249, 1);   
   SETUP_CCP1(CCP_PWM);
   SET_PWM1_DUTY(0); 
   OUTPUT_LOW(MOTOR_PIN);
   WHILE(TRUE) {
      IF(!INPUT(BTN0)) {
         DELAY_MS(50);
         WHILE(!INPUT(BTN0));
         DELAY_MS(50);
         IF(MODE == 0) {
            MODE = 1;
            HIEN_CHU('-', '-');
            DELAY_RANDOM = (RAND() % 3 + 1) * 500; 
            T = 0;

            WHILE(T < DELAY_RANDOM) {
               DELAY_MS(10);
               T += 10;
               IF(!INPUT(BTN0)) { 
                  HIEN_CHU('E','E');
                  DELAY_MS(1000);
                  MODE = 0;
                  HIEN_SO(0,0);
                  BREAK;
               }
            }
            IF(MODE == 1) {
               HIEN_CHU('G','O');
               MODE = 2;
               REACTION_TIME = 0;
            }
         }
         ELSE IF(MODE == 2) {
            UNSIGNED INT8 CHUC, DONVI;
            CHUC = (REACTION_TIME/10)%10;
            DONVI = REACTION_TIME%10;
            HIEN_SO(CHUC, DONVI);
            PWM_VALUE = 1000 - (REACTION_TIME * 8);
            IF(PWM_VALUE < 200) PWM_VALUE = 200;
            IF(PWM_VALUE > 1000) PWM_VALUE = 1000;
            SET_PWM1_DUTY(PWM_VALUE);
            FOR(INT I=0; I<10; I++) { 

               IF(I % 2 == 0) {
                  HIEN_SO(CHUC, DONVI);
                  BUZZER[1]= (REACTION_TIME <= 30) ? 0B00100000 : 0;
               } 
               ELSE {
                  L7D[0]=0; L7D[1]=0;
                  WRITE_EXPANDED_OUTPUTS_7DOAN(L7D);
                  BUZZER[1]=0;
               }

               WRITE_EXPANDED_OUTPUTS_BUZZER(BUZZER);
               DELAY_MS(500);
            }
            SET_PWM1_DUTY(0);           
            BUZZER[1]=0;
            WRITE_EXPANDED_OUTPUTS_BUZZER(BUZZER);      
            HIEN_SO(0,0);               
            MODE = 0;
         }
      }
      IF(MODE == 2) {
         DELAY_MS(10);
         REACTION_TIME++;
         IF(REACTION_TIME > 99) REACTION_TIME = 99;
      }
   }
}

