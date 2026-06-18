#INCLUDE<16F887.H>
#DEVICE ADC=10
#FUSES HS,PUT
#USE DELAY(CLOCK=20M)
#USE RS232(BAUD=9600,BITS=8,STOP=1,PARITY=N,XMIT=PIN_C6,RCV=PIN_C7)
UNSIGNED INT8 DATA;
UNSIGNED INT16 ND;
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
SET_TRIS_C(0X80);
SET_TRIS_D(0);
SET_TRIS_E(0);
LCD_INIT();
SETUP_ADC(ADC_CLOCK_DIV_32);
SETUP_ADC_PORTS(SAN0|VSS_VDD);
LCD_GOTOXY(1,1);
LCD_PUTC("HCMUTE");
LCD_GOTOXY(1,2);
LCD_PUTC("23161289");
DELAY_MS(500);
LCD_GOTOXY(1,1);
LCD_PUTC("                ");
LCD_GOTOXY(1,2);
LCD_PUTC("                ");
WHILE(TRUE)
{

SET_ADC_CHANNEL(0);
DELAY_US(20);
ND=READ_ADC()/2.046;
LCD_GOTOXY(1,1);
LCD_PUTC("SPKT");
LCD_GOTOXY(1,2);
PRINTF(LCD_PUTC,"%03LU",ND);
PUTC(ND);
}
}
