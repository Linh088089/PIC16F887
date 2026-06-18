#INCLUDE<16F887.H>
#FUSES PUT,HS
#USE DELAY(CLOCK=20M)
#define LCD_ENABLE_PIN  PIN_E0                                  
#define LCD_RS_PIN      PIN_E1                                 
#define LCD_RW_PIN      PIN_E2                               
#define LCD_DATA4       PIN_D4                              
#define LCD_DATA5       PIN_D5                                
#define LCD_DATA6       PIN_D6                                 
#define LCD_DATA7       PIN_D7    
#INCLUDE<LCD.C>
UNSIGNED INT8  GIO=0;
UNSIGNED INT8  PHUT=0;
UNSIGNED INT8  GIAY=0;
VOID MAIN()
{
SET_TRIS_D(0X00);
SET_TRIS_E(0X00);
LCD_INIT(); //KHAI BAO SU DUNG LCD
WHILE(TRUE)
{
GIAY++;
DELAY_MS(100);
IF(GIAY>60){
GIAY=0;
PHUT++;
}
IF(PHUT>60){
PHUT=0;
GIO++;
}
IF(GIO>23){
GIO=0;
}
LCD_GOTOXY(4,1);
LCD_PUTC("THOI GIAN");
LCD_GOTOXY(4,2);
PRINTF(LCD_PUTC,"%02U",GIO);
LCD_GOTOXY(7,2);
PRINTF(LCD_PUTC,"%02U",PHUT);
LCD_GOTOXY(10,2);
PRINTF(LCD_PUTC,"%02U",GIAY);
}
}
