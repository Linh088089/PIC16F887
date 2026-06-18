#include <18F6722.h>
#DEVICE ADC=10
#fuses HS,MCLR
#use delay(clock=40MHz)

//--------------- PIN / DRIVER ---------------//
#define EXP_OUT_ENABLE_7DOAN   PIN_F6  
#define EXP_OUT_ENABLE_32LED   PIN_B3   
#define EXP_OUT_ENABLE_32LEDR  PIN_B3   
#define EXP_OUT_ENABLE_BUZZER  PIN_F4   
#define EXP_OUT_CLOCK          PIN_D6   
#define EXP_OUT_DO             PIN_D4   
#define G_ALL                  PIN_C5 

#define NUMBER_OF_74595_32LED  4
#include <74595_32LED.c>

#define NUMBER_OF_74595_BUZZER 2
#include <74595_BUZZER.c>

#define NUMBER_OF_74595_7DOAN  8
#include <74595_7DOAN.c>

// NÚT
#define BTN0  PIN_B6
#define BTN1  PIN_F1
#define BTN2  PIN_B4
#define BTN3  PIN_B7
#define RESET PIN_G5

// B?NG MÃ 7 ÐO?N (COMMON-CATHODE): bit=1 b?t do?n
CONST UNSIGNED CHAR MA7DOAN[10] = {0x3F,0x06,0x5B,0x4F,0x66,0x6D,0x7D,0x07,0x7F,0x6F};

//--------------- THÔNG S? ---------------//
#define BLINK_HALF_MS   300      // 300ms sáng / 300ms t?t
#define DEBOUNCE_MS     20
#define LONGPRESS_MS    3000
#define BLANK_SEG       0x00     // t?t h?t do?n (common-cathode)

//--------------- BI?N TOÀN C?C ---------------//
UNSIGNED INT8  LED[4];
UNSIGNED INT8  BUZZER[2];
UNSIGNED INT8  L7D[8];               // 8 digit (m?i ph?n t? là BYTE do?n)

UNSIGNED INT32 ND1 = 0;              // do t? AN0 (0..99 sau scale)
UNSIGNED INT32 ND2 = 30;             // GI?I H?N M?C Ð?NH = 30

UNSIGNED INT8  MODE = 0;             // 0:xem, 1:tang, 2:gi?m (khi S==1)
UNSIGNED INT8  S    = 0;             // 0: hi?n th? ND1, 1: di?u ch?nh ND2

UNSIGNED INT8  LAST_BTN0 = 1;        // nh? tr?ng thái tru?c (pull-up)
UNSIGNED INT16 PRESS_MS  = 0;        // d?m th?i gian gi?
UNSIGNED INT16 BLINK_MS  = 0;        // d?m nh?p nháy
INT1           BLINK_ON  = 1;

//--------------- CHUONG TRÌNH CHÍNH ---------------//
void main() 
{
   output_low(G_ALL); // b?t hi?n th? (n?u enable toàn c?c active-low)
   // output_low(EXP_OUT_ENABLE_32LED);
   // output_low(EXP_OUT_ENABLE_7DOAN);
   // output_low(EXP_OUT_ENABLE_BUZZER);

   // BUZZER OFF
   BUZZER[0] = 0x00; BUZZER[1] = 0x00;
   write_expanded_outputs_BUZZER(BUZZER);

   // LED OFF
   LED[0]=0; LED[1]=0; LED[2]=0; LED[3]=0;
   write_expanded_outputs_32LED(LED);

   // 7 ÐO?N OFF (ghi blank ban d?u)
   for (UNSIGNED INT8 i=0; i<8; i++) L7D[i] = BLANK_SEG;
   WRITE_EXPANDED_OUTPUTS_7DOAN(L7D);

   // ADC
   SETUP_ADC(ADC_CLOCK_DIV_32);
   SETUP_ADC_PORTS(AN0_TO_AN4 | VSS_VDD);

   // Tr?ng thái kh?i d?ng theo yêu c?u
   S = 0; MODE = 0; LAST_BTN0 = 1; BLINK_MS = 0; BLINK_ON = 1;
   delay_ms(100); // ?n d?nh ngu?n/nút

   // Hi?n th? ND1 ngay lúc kh?i d?ng
   SET_ADC_CHANNEL(0); delay_us(20);
   ND1 = READ_ADC() / 2.046; if (ND1 > 99) ND1 = 99;
   L7D[0] = MA7DOAN[ND1 % 10];
   L7D[1] = MA7DOAN[(ND1 / 10) % 10];
   L7D[2] = BLANK_SEG; L7D[3] = BLANK_SEG; L7D[4] = BLANK_SEG; L7D[5] = BLANK_SEG; L7D[6] = BLANK_SEG; L7D[7] = BLANK_SEG;
   WRITE_EXPANDED_OUTPUTS_7DOAN(L7D);

   while(TRUE)
   {
      // ====== NH?N GI? 3s (LONG PRESS) ====== //
      if (input(BTN0) == 0)          // dang nh?n
      {
         PRESS_MS = 0;
         while (input(BTN0) == 0)
         {
            delay_ms(10);
            PRESS_MS += 10;
            if (PRESS_MS >= LONGPRESS_MS)
            {
               // X? lý long-press theo yêu c?u
               if (S == 1)
               {
                  if (MODE == 0)      { MODE = 1; }          // 0 -> 1 (tang)
                  else if (MODE == 1) { MODE = 2; }          // 1 -> 2 (gi?m)
                  else                { MODE = 0; S = 0; }   // 2 -> v? S=0
               }
               // ? S==0: long-press gi? nguyên (theo d?)

               // ch? nh? ra d? tránh c?ng d?n
               while (input(BTN0) == 0) { delay_ms(10); }
               delay_ms(DEBOUNCE_MS);
               LAST_BTN0 = 1;
               break;
            }
         }
      }

      // ====== NH?N NG?N (EDGE) ====== //
      // c?nh xu?ng
      if (input(BTN0) == 0 && LAST_BTN0 == 1)
      {
         delay_ms(DEBOUNCE_MS);
         if (input(BTN0) == 0) LAST_BTN0 = 0;
      }
      // c?nh lên
      if (input(BTN0) == 1 && LAST_BTN0 == 0)
      {
         delay_ms(DEBOUNCE_MS);
         if (input(BTN0) == 1)
         {
            LAST_BTN0 = 1;

            if (S == 0)
            {
               // T? S=0 -> vào S=1, MODE=0
               S = 1; MODE = 0;
            }
            else // S == 1
            {
               if (MODE == 1) { if (ND2 < 99) ND2++; }     // tang
               else if (MODE == 2) { if (ND2 > 0) ND2--; } // gi?m
               // MODE==0: b?m ng?n không làm gì
            }
         }
      }

      // ====== HI?N TH? ====== //
      if (S == 0)
      {
         // Ð?c ND1 t? AN0
         SET_ADC_CHANNEL(0); delay_us(20);
         ND1 = READ_ADC() / 2.046; if (ND1 > 99) ND1 = 99;

         if (ND1 > ND2)
         {
            // NH?P NHÁY ND1 b?ng G_ALL (b?t/t?t toàn hi?n th?)
            BLINK_MS += 50;   // vì delay vòng du?i = 50ms
            if (BLINK_MS >= BLINK_HALF_MS) { BLINK_MS = 0; BLINK_ON = !BLINK_ON; }

            // c?p nh?t d? li?u ND1 lên 2 digit d?u b?ng MA7DOAN
            L7D[0] = MA7DOAN[ND1 % 10];
            L7D[1] = MA7DOAN[(ND1 / 10) % 10];
            L7D[2] = BLANK_SEG; L7D[3] = BLANK_SEG; L7D[4] = BLANK_SEG; L7D[5] = BLANK_SEG; L7D[6] = BLANK_SEG; L7D[7] = BLANK_SEG;
            WRITE_EXPANDED_OUTPUTS_7DOAN(L7D);

            if (BLINK_ON) output_low(G_ALL);   // hi?n th? ON
            else          output_high(G_ALL);  // toàn màn OFF -> nhìn nhu nh?p nháy
         }
         else
         {
            // Không nh?p nháy
            output_low(G_ALL);                 // d?m b?o dang b?t hi?n th?
            BLINK_MS = 0; BLINK_ON = 1;

            L7D[0] = MA7DOAN[ND1 % 10];
            L7D[1] = MA7DOAN[(ND1 / 10) % 10];
            L7D[2] = BLANK_SEG; L7D[3] = BLANK_SEG; L7D[4] = BLANK_SEG; L7D[5] = BLANK_SEG; L7D[6] = BLANK_SEG; L7D[7] = BLANK_SEG;
            WRITE_EXPANDED_OUTPUTS_7DOAN(L7D);
         }
      }
      else // S == 1
      {
         // Hi?n th? ND2 b?ng MA7DOAN ? 2 digit d?u (không d?c ADC)
         output_low(G_ALL);                     // d?m b?o hi?n th? b?t
         if (ND2 > 99) ND2 = 99;               // b?o v?

         L7D[0] = MA7DOAN[ND2 % 10];
         L7D[1] = MA7DOAN[(ND2 / 10) % 10];
         L7D[2] = BLANK_SEG; L7D[3] = BLANK_SEG; L7D[4] = BLANK_SEG; L7D[5] = BLANK_SEG; L7D[6] = BLANK_SEG; L7D[7] = BLANK_SEG;
         WRITE_EXPANDED_OUTPUTS_7DOAN(L7D);
      }

      // Nh?p vòng: 50ms (phù h?p debounce & nháy)
      delay_ms(50);
   }
}

