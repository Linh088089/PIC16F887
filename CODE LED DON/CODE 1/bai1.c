#include <16F887.h>
#fuses HS, PUT, NOWDT, NOLVP
#use delay(clock=20M)

void main()
{
   setup_adc_ports(NO_ANALOGS);   // T?t analog
   setup_adc(ADC_OFF);            // T?t ADC

   set_tris_a(0x04);              // RA2 input: 0000 0100
   set_tris_d(0x00);              // PORTD output

   output_low(PIN_D0);            // T?t LED ban d?u

   while(TRUE)
   {
      if(input(PIN_A2) == 0)      // Nh?n nút, RA2 = 0
      {
         output_high(PIN_D0);     // B?t LED
      }
      else
      {
         output_low(PIN_D0);      // T?t LED
      }
   }
}
