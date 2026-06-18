#INCLUDE<16F887.H>
#FUSES HS,PUT
#USE DELAY(CLOCK=20M)
#USE RS232(BAUD=9600,BITS=8,STOP=1,PARITY=N,XMIT=PIN_C6,RCV=PIN_C7)
#define LCD_ENABLE_PIN  PIN_E0                                   
#define LCD_RS_PIN      PIN_E1                                   
#define LCD_RW_PIN      PIN_E2                                   
#define LCD_DATA4       PIN_D4                                
#define LCD_DATA5       PIN_D5                                 
#define LCD_DATA6       PIN_D6   
#define LCD_DATA7       PIN_D7  
#INCLUDE<LCD.C>
UNSIGNED INT16 DATA;
UNSIGNED INT16 ND;
UNSIGNED INT16 ND_TMP;
VOID MAIN()
{
SET_TRIS_C(0X80);
SET_TRIS_D(0);
SET_TRIS_E(0);
LCD_INIT();
WHILE(TRUE)
{
IF(KBHIT()==1)
{
DATA=GETC();
IF(DATA>=0X30 && DATA<=0X39)
{
ND=DATA-0X30;
}
ELSE IF(ND>9) ND=ND*10;
}
LCD_GOTOXY(1,1);
PRINTF(LCD_PUTC,"%02LU",ND);
LCD_PUTC(223);
LCD_PUTC('C');
}
}
