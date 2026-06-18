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
VOID MAIN()
{
SET_TRIS_D(0X00);
SET_TRIS_E(0X00);
LCD_INIT(); //KHAI BAO SU DUNG LCD
WHILE(TRUE)
{
//LCD_GOTOXY(1,1);
//LCD_GOTOXY(7,1);// XUAT KQ RA O GIUA LAY 16-SOKITU=A/2
//LCD_PUTC("MOI");
//DELAY_MS(500);
//LCD_GOTOXY(1,1);
//LCD_GOTOXY(7,1);
//LCD_PUTC("   ");
//DELAY_MS(500);
LCD_GOTOXY(1,1);// XUAT KQ RA O GIUA LAY 16-SOKITU=A/2
LCD_PUTC("I LOVE YOU");
LCD_GOTOXY(8,2);
LCD_PUTC("CHU CO MO");
DELAY_MS(500);

}
}
