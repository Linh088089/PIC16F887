#INCLUDE<16F887.H>
#fuses INTRC_IO
#USE DELAY(CLOCK=8M)
const int8 Maled[10]={0xc0,0xf9,0xa4,0xb0,0x99,0x92,0x82,0xf8,0x80,0x90};

int16 i,x;
void hienthi()
{
   output_a(0x02);      //hang chuc sang
   output_b(Maled[x/10]);
   delay_us(200);
   output_b(255);
      
   output_a(0x01);      //hang chuc sang
   output_b(Maled[x%10]);
   delay_us(200);
   output_b(255);
}
void main()
{
   set_tris_b(0x00);
   x = 30;
   while(TRUE)
   {
      for(i=0;i<1000;i++)
      {
         hienthi();
      }
      x++;
      if(x>79) x=30;
      //TODO: User Code
   }
}

