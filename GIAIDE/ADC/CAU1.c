#INCLUDE<16F887.H>
#DEVICE ADC=10
#FUSES HS,PUT
#USE DELAY(CLOCK=20M)
UNSIGNED INT8 ND;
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
SET_TRIS_A(0XFF);
SET_TRIS_D(0);
SET_TRIS_E(0);
LCD_INIT();
SETUP_ADC(ADC_CLOCK_DIV_32);
SETUP_ADC_PORTS(SAN0|VSS_VDD);
WHILE(TRUE)
{
SET_ADC_CHANNEL(0);
DELAY_US(20);
ND=READ_ADC()/2.046;
LCD_GOTOXY(1,1);
PRINTF(LCD_PUTC,"T:%03U",ND);
IF(ND<50)
{
LCD_GOTOXY(1,2);
LCD_PUTC("                ");
}
ELSE IF(ND>=50)
{
LCD_GOTOXY(1,2);
LCD_PUTC("ALARM");
}
}
}
