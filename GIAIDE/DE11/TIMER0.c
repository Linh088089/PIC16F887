
#INCLUDE<16F887.H>
#FUSES HS,PUT
#USE DELAY(CLOCK=20M)
#BIT TMR0IF=0X0B.2
#DEFINE PULSE PIN_E2
UNSIGNED INT8 COUNT=0;

VOID MAIN()
{
   SET_TRIS_E (0) ;
   SETUP_TIMER_0 (T0_INTERNAL|T0_DIV_2) ;
   SET_TIMER0(131); //ST = 256 - [0.5 * 20.10 ^ 6] / 4000 * 10 * 2 = 131
   WHILE (TRUE)
   {
      IF (TMR0IF == 1)
      {
         COUNT++;
         TMR0IF = 0;
         SET_TIMER0(131);

         IF (COUNT == 25)
         {
            OUTPUT_TOGGLE (PULSE) ;
            COUNT = 0;
         }
      }
      
   }
}

