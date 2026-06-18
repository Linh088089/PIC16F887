#INCLUDE<16F887.H>
#FUSES HS,PUT
#USE DELAY(CLOCK=20M)
#define LCD_ENABLE_PIN  PIN_E0                                   
#define LCD_RS_PIN      PIN_E1                                   
#define LCD_RW_PIN      PIN_E2                                   
#define LCD_DATA4       PIN_D4                                
#define LCD_DATA5       PIN_D5                                 
#define LCD_DATA6       PIN_D6   
#define LCD_DATA7       PIN_D7  
#INCLUDE<LCD.C>
#DEFINE R_S PIN_B0
UNSIGNED INT8 SP;
INT1 S=0;
VOID MAIN()
{
SET_TRIS_D(0);
SET_TRIS_E(0);
SET_TRIS_C(0XFF);
LCD_INIT();
SETUP_TIMER_1(T1_EXTERNAL|T1_DIV_BY_1);
SET_TIMER1(0);
WHILE(TRUE)
{
SP=GET_TIMER1();
IF(SP>24) 
{
SETUP_TIMER_1(T1_EXTERNAL|T1_DIV_BY_1);
SET_TIMER1(1);
}
LCD_GOTOXY(1,1);
PRINTF(LCD_PUTC,"SP=%02U",SP);
IF(!INPUT(R_S))
{
S=~S;
LCD_GOTOXY(1,2);
LCD_PUTC("           ");
IF(S==0)
{
SETUP_TIMER_1(T1_EXTERNAL|T1_DIV_BY_1);
LCD_GOTOXY(1,2);
LCD_PUTC("DANG DEM");
}
ELSE
{
SETUP_TIMER_1(T1_DISABLED);
LCD_GOTOXY(1,2);
LCD_PUTC("DUNG DEM");
}
WHILE(!INPUT(R_S));
DELAY_MS(50);
}
ELSE;
}
}
