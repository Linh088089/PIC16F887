#include <18F6722.h>
#fuses HS,NOWDT,NOPROTECT
#use delay(clock=40000000)
UNSIGNED INT32 L=200;

void main() {
   setup_timer_2(T2_DIV_BY_16,499, 1);  
   SET_TIMER2(0);
   setup_ccp1(CCP_OFF);   
   OUTPUT_LOW(PIN_C2);
   while(TRUE)
   {
     IF(L<=1023)
     {
     SETUP_CCP1(CCP_PWM);
     SET_PWM1_DUTY((INT32) L=L+100);
     }
     ELSE
     {
     setup_ccp1(CCP_OFF);   
     OUTPUT_LOW(PIN_C2);
     L=200;
   }
   }
}

