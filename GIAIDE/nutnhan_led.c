#include <16F887.h>
#fuses HS, PUT, NOWDT, NOLVP
#use delay(clock=20M)

void main()
{
   int1 status = 0;   // 0: LED t?t, 1: LED sáng

   setup_adc_ports(NO_ANALOGS);   // T?t chân analog
   setup_adc(ADC_OFF);            // T?t ADC

   set_tris_e(0x04);              // RE2 input: 0000 0100
   set_tris_d(0x00);              // PORTD output

   output_low(PIN_D0);            // Ban d?u t?t LED

   while(TRUE)
   {
      if(input(PIN_E2) == 0)      // Nh?n nút RE2
      {
         delay_ms(20);            // Ch?ng d?i nút

         if(input(PIN_E2) == 0)   // Ki?m tra nút v?n dang nh?n
         {
            status = !status;     // Ð?o tr?ng thái LED

            if(status == 1)
            {
               output_high(PIN_D0);   // B?t LED
            }
            else
            {
               output_low(PIN_D0);    // T?t LED
            }

            while(input(PIN_E2) == 0); // Ch? th? nút
         }
      }
   }
}
