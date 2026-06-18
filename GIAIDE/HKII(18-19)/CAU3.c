#INCLUDE<16F887.H>
#DEVICE ADC=10
#FUSES HS,PUT
#USE DELAY(CLOCK=20M)
#DEFINE CH1 PIN_B1
#DEFINE CH2 PIN_B2
#DEFINE CH1_2 PIN_B3
#DEFINE STOP PIN_B4
UNSIGNED INT8 ND1;
UNSIGNED INT8 ND2;
UNSIGNED INT8 MODE=3;
#define LCD_ENABLE_PIN  PIN_E0                                   
#define LCD_RS_PIN      PIN_E1                                   
#define LCD_RW_PIN      PIN_E2                                   
#define LCD_DATA4       PIN_D4                                
#define LCD_DATA5       PIN_D5                                 
#define LCD_DATA6       PIN_D6   
#define LCD_DATA7       PIN_D7 
#INCLUDE<LCD.C>
VOID MAIN()
{
SET_TRIS_B(0XFF);
SET_TRIS_A(0XFF);
SET_TRIS_E(0);
SET_TRIS_D(0);
LCD_INIT();
SETUP_ADC(ADC_CLOCK_DIV_32);
SETUP_ADC_PORTS(SAN1|SAN2|VSS_VDD);
WHILE(TRUE)
{
IF(!INPUT(CH1))
{
LCD_GOTOXY(1,1);
LCD_PUTC("                ");
LCD_GOTOXY(1,2);
LCD_PUTC("                ");
MODE=0;
}
ELSE IF(!INPUT(CH2))
{
LCD_GOTOXY(1,1);
LCD_PUTC("                ");
LCD_GOTOXY(1,2);
LCD_PUTC("                ");
MODE=1;
}
ELSE IF(!INPUT(CH1_2))
{
LCD_GOTOXY(1,1);
LCD_PUTC("                ");
LCD_GOTOXY(1,2);
LCD_PUTC("                ");
MODE=2;
}
ELSE IF(!INPUT(STOP))
{
LCD_GOTOXY(1,1);
LCD_PUTC("                ");
LCD_GOTOXY(1,2);
LCD_PUTC("                ");
MODE=3;
}
IF(MODE==0)
{
SET_ADC_CHANNEL(1);
DELAY_US(20);
ND1=READ_ADC()/2.046;
LCD_GOTOXY(1,1);
PRINTF(LCD_PUTC,"CH1=%02U",ND1);
LCD_PUTC(223);
LCD_PUTC('C');
LCD_GOTOXY(1,2);
LCD_PUTC("CH2=OFF");
LCD_GOTOXY(13,2);
LCD_PUTC("[X]");
}
ELSE IF(MODE==1)
{
SET_ADC_CHANNEL(2);
DELAY_US(20);
ND2=READ_ADC()/2.046;
LCD_GOTOXY(1,2);
PRINTF(LCD_PUTC,"CH2=%02U",ND2);
LCD_PUTC(223);
LCD_PUTC('C');
LCD_GOTOXY(1,1);
LCD_PUTC("CH1=OFF");
LCD_GOTOXY(13,1);
LCD_PUTC("[X]");
}
ELSE IF(MODE==2)
{
SET_ADC_CHANNEL(1);
DELAY_US(20);
ND1=READ_ADC()/2.046;
LCD_GOTOXY(1,1);
PRINTF(LCD_PUTC,"CH1=%02U",ND1);
LCD_PUTC(223);
LCD_PUTC('C');
SET_ADC_CHANNEL(2);
DELAY_US(20);
ND2=READ_ADC()/2.046;
LCD_GOTOXY(1,2);
PRINTF(LCD_PUTC,"CH2=%02U",ND2);
LCD_PUTC(223);
LCD_PUTC('C');
}
ELSE IF(MODE==3)
{
LCD_GOTOXY(1,1);
LCD_PUTC("CH1=OFF");
LCD_GOTOXY(13,1);
LCD_PUTC("[X]");
LCD_GOTOXY(1,2);
LCD_PUTC("CH2=OFF");
LCD_GOTOXY(13,2);
LCD_PUTC("[X]");
}
if(MODE != 3) // tat stop
{
   if(MODE != 1) //tat ch2 bat ch1 &ch1_2
   {
      if(ND1 < 50)
         { LCD_GOTOXY(13,1); LCD_PUTC("[L]"); }
      else
         { LCD_GOTOXY(13,1); LCD_PUTC("[H]"); }
   }

   if(MODE != 0)//tat ch1 bat ch2 &ch1_2
   {
      if(ND2 < 50)
         { LCD_GOTOXY(13,2); LCD_PUTC("[L]"); }
      else
         { LCD_GOTOXY(13,2); LCD_PUTC("[H]"); }
   }
}

IF(ND1>=50||ND2>=50)
{
OUTPUT_HIGH(PIN_D0);
}
ELSE
{
OUTPUT_LOW(PIN_D0);
}
}
}
