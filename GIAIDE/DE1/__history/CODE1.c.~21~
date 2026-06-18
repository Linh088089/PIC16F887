#INCLUDE<16F887.H>
#DEVICE ADC=10
#FUSES HS,PUT
#USE DELAY(CLOCK=20M)
#define LCD_ENABLE_PIN  PIN_D0                                   
#define LCD_RS_PIN      PIN_D1                                   
#define LCD_RW_PIN      PIN_D2                                   
#define LCD_DATA4       PIN_D4                                
#define LCD_DATA5       PIN_D5                                 
#define LCD_DATA6       PIN_D6   
#define LCD_DATA7       PIN_D7  
#INCLUDE<LCD.C>
UNSIGNED INT16 TEMPT;
VOID MAIN()
{
SET_TRIS_C(0);
SET_TRIS_D(0);
SET_TRIS_A(0XFF);
LCD_INIT();
SETUP_ADC(ADC_CLOCK_DIV_32);
SETUP_ADC_PORTS(SAN5|VSS_VDD);
WHILE(TRUE)
{
SET_ADC_CHANNEL(1);
DELAY_MS(20);
TEMPT=READ_ADC()/3.41;
LCD_GOTOXY(2,1);
LCD_PUTC("NHIET DO L35");
LCD_GOTOXY(6,2);
PRINTF(LCD_PUTC,"%02LU",TEMPT);
LCD_PUTC(223);
LCD_PUTC('C');
}
}
