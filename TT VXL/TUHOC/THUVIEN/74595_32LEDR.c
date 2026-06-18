#ifndef __74595_32LEDR_H__
#define __74595_32LEDR_H__

#define EXP_OUT_ENABLE_32LEDR  PIN_B3   // LE
#define EXP_OUT_CLOCK          PIN_D6   // SCK
#define EXP_OUT_DO             PIN_D4   // SDI
#define NUMBER_OF_74595_32LEDR 4

//=================================================
// Ghi d? li?u ra 74HC595 (MSB trý?c)
//=================================================
void write_expanded_outputs_32LEDR(int8 *eo) {
   int8 i, j;

   output_low(EXP_OUT_CLOCK);
   output_low(EXP_OUT_ENABLE_32LEDR);

   // D?ch t?ng byte ra 74HC595
   for(i=0; i<NUMBER_OF_74595_32LEDR; i++) {
      int8 data = eo[i];
      // Xu?t 8 bit MSB trý?c
      for(j=0; j<8; j++) {
         if((data & 0x80) == 0)
            output_low(EXP_OUT_DO);
         else
            output_high(EXP_OUT_DO);

         output_high(EXP_OUT_CLOCK);
         output_low(EXP_OUT_CLOCK);

         data <<= 1;
      }
   }

   // Ch?t d? li?u ra LED
   output_high(EXP_OUT_ENABLE_32LEDR);
   output_low(EXP_OUT_ENABLE_32LEDR);
}

//=================================================
// Xu?t d? li?u d?ng 4 BYTE (32 bit)
//=================================================
// X3 ? D25..D32
// X2 ? D17..D24
// X1 ? D9..D16
// X0 ? D1..D8
void OUTPUT_32LEDR_4BYTE(int8 X3, int8 X2, int8 X1, int8 X0) {
   int8 leds[4];
   leds[0] = X3;
   leds[1] = X2;
   leds[2] = X1;
   leds[3] = X0;
   write_expanded_outputs_32LEDR(leds);
}

//=================================================
// Xu?t d? li?u d?ng 2 WORD (32 bit)
//=================================================
void OUTPUT_32LEDR_2WORD(int16 X1, int16 X0) {
   int8 leds[4];
   leds[0] = make8(X1,1);   // high byte
   leds[1] = make8(X1,0);   // low byte
   leds[2] = make8(X0,1);
   leds[3] = make8(X0,0);
   write_expanded_outputs_32LEDR(leds);
}

//=================================================
// Xu?t d? li?u d?ng 1 DWORD (32 bit)
//=================================================
void OUTPUT_32LEDR_1DW(int32 X) {
   int8 leds[4];
   leds[0] = make8(X,3);   // MSB
   leds[1] = make8(X,2);
   leds[2] = make8(X,1);
   leds[3] = make8(X,0);   // LSB
   write_expanded_outputs_32LEDR(leds);
}

//=================================================
// Xu?t d? li?u d?ng 1 BYTE (8 bit)
//=================================================
// Ch? ði?u khi?n D1..D8, các LED khác t?t
void OUTPUT_32LEDR_1BYTE(int8 X) {
   int8 leds[4] = {0,0,0,0};
   leds[3] = X;   // Byte cu?i ? D1..D8
   write_expanded_outputs_32LEDR(leds);
}

#endif

