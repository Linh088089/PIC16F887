
#INCLUDE<16F887.H>
#FUSES HS,PUT
#USE DELAY(CLOCK=20M)
#DEFINE DP PIN_E0
#DEFINE DT PIN_E1
#DEFINE INC PIN_E2

UNSIGNED INT8 X=0X0F;

VOID MAIN()
{
   SET_TRIS_D(0);
   SET_TRIS_E(0XFF);
   OUTPUT_D(0X0F);

   WHILE(TRUE)
   {
      IF(!INPUT(DP))
      {
         DELAY_MS(50);
         X=(X>>1)|(X<<7);
         WHILE(!INPUT(DP));
         DELAY_MS(50);
      }

      ELSE IF(!INPUT(DT))
      {
         DELAY_MS(50);
         X=(X<<1)|(X>>7);
         WHILE(!INPUT(DT));
         DELAY_MS(50);
      }

      ELSE IF(!INPUT(INC))
      {
         DELAY_MS(50);
         X=~X;
         WHILE(!INPUT(INC));
         DELAY_MS(50);
      }

      OUTPUT_D(X);
   }
}

