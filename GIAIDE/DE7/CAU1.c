#include <16F887.h>
#fuses INTRC
#use delay(clock=8M)
#define LCD_ENABLE_PIN  PIN_C0                                   
#define LCD_RS_PIN      PIN_C1                                   
#define LCD_RW_PIN      PIN_C2                                   
#define LCD_DATA4       PIN_C4                                
#define LCD_DATA5       PIN_C5                                 
#define LCD_DATA6       PIN_C6   
#define LCD_DATA7       PIN_C7 
#INCLUDE<LCD.C>
#define N1   PIN_D1
#define N2   PIN_D2
#define N3   PIN_D3
#define N4   PIN_D4
#define N5   PIN_D5
#define SHOW PIN_E1
   char hang1[17];
   unsigned int8 vi_tri = 15; ;
   UNSIGNED INT8 i=0;


void main() {
   set_tris_c(0x00);   // LCD xu?t
   set_tris_d(0x3E);   // D1–D5 là input
   set_tris_e(0x02);   // E1 là input
   lcd_init();
   lcd_gotoxy(1,1);
   LCD_PUTC("                ");
 lcd_gotoxy(1,2);
   LCD_PUTC("                ");
   while(TRUE) {
      if(!input(N1) && vi_tri >= 0) { hang1[vi_tri] = '1'; vi_tri--;  while(!input(N1)); delay_ms(300); }
      if(!input(N2) && vi_tri >= 0) { hang1[vi_tri] = '2'; vi_tri--;  while(!input(N2));delay_ms(300); }
      if(!input(N3) && vi_tri >= 0) { hang1[vi_tri] = '3'; vi_tri--;  while(!input(N3));delay_ms(300); }
      if(!input(N4) && vi_tri >= 0) { hang1[vi_tri] = '4'; vi_tri--;  while(!input(N4));delay_ms(300); }
      if(!input(N5) && vi_tri >= 0) { hang1[vi_tri] = '5'; vi_tri--;  while(!input(N5));delay_ms(300); }

      lcd_gotoxy(1, 1);
      for(int i = 0; i < 16; i++) {
         printf(lcd_putc, "%c", hang1[i]);
      }
      if(!input(SHOW))
      {
         lcd_gotoxy(1, 2);
         for(int i = 0; i < 16; i++)
         {
      
               if(hang1[i] % 2 == 0) {
                  printf(lcd_putc, "%c", hang1[i]); 
               } else 
               {
                  lcd_putc(' '); 
               }
            } 
      }
   }
}

