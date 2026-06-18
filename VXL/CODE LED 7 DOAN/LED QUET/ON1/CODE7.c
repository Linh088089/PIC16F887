
#INCLUDE<16F887.H>
#FUSES HS,PUT
#USE DELAY(CLOCK=20M)

CONST UNSIGNED CHAR MA7DOAN[10]={0XC0,0XF9,0XA4,0XB0,0X99,0X92,0X82,0XF8,0X80,0X90};
#DEFINE MOD PIN_E0
#DEFINE UP PIN_E1
#DEFINE DW PIN_E2

UNSIGNED INT8 MODE=2;
UNSIGNED INT8 RED=0;
UNSIGNED INT8 BLUE=0;
UNSIGNED INT8 LEVEL=0;
UNSIGNED INT16 I=0;
INT1 S=1;

VOID MAIN()
{
   SET_TRIS_E(0XFF);
   SET_TRIS_C(0);
   SET_TRIS_D(0);
   OUTPUT_C(0X0F);
   OUTPUT_D(MA7DOAN[0]);

   WHILE(TRUE)
   {
      IF(!INPUT(MOD))
      {
         DELAY_MS(50);
         MODE++;
         IF(MODE>2) MODE=0;
         WHILE(!INPUT(MOD));
         DELAY_MS(50);
      }

      ELSE;

      IF(MODE==0)
      {
         OUTPUT_C(0X02);
         OUTPUT_D(0X7F);
         DELAY_US(200);

         IF(!INPUT(UP))
         {
            DELAY_MS(50);
            RED++;
            IF(RED>99) RED=0;
            S=0;
            WHILE(!INPUT(UP));
            DELAY_MS(50);
         }

         ELSE IF(!INPUT(DW))
         {
            DELAY_MS(50);
            RED--;
            IF(RED==255) RED=99;
            S=1;
            WHILE(!INPUT(DW));
            DELAY_MS(50);
         }
      }

      ELSE IF(MODE==1)
      {
         OUTPUT_C(0X08);
         OUTPUT_D(0X7F);
         DELAY_US(200);

         IF(!INPUT(UP))
         {
            DELAY_MS(50);
            BLUE++;
            IF(BLUE>99) BLUE=0;
            S=0;
            WHILE(!INPUT(UP));
            DELAY_MS(50);
         }

         ELSE IF(!INPUT(DW))
         {
            DELAY_MS(50);
            BLUE--;
            IF(BLUE==255) BLUE=99;
            S=1;
            WHILE(!INPUT(DW));
            DELAY_MS(50);
         }
      }

      ELSE IF(MODE=2)
      {
      }

      OUTPUT_C(0X01);
      OUTPUT_D(MA7DOAN[RED/10]);
      DELAY_US(200);
      OUTPUT_D(0XFF);
      
      OUTPUT_C(0X02);
      OUTPUT_D(MA7DOAN[RED%10]);
      DELAY_US(200);
      OUTPUT_D(0XFF);
      
      OUTPUT_C(0X04);
      OUTPUT_D(MA7DOAN[BLUE/10]);
      DELAY_US(200);
      OUTPUT_D(0XFF);
      
      OUTPUT_C(0X08);
      OUTPUT_D(MA7DOAN[BLUE%10]);
      DELAY_US(200);
      OUTPUT_D(0XFF);
   }
}

