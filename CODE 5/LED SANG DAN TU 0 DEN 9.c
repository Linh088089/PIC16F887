#include<16f887.h>
#fuses put,hs
#use delay(clock=20m)
const unsigned char ma7doan[10]={0xc0,0xf9,0xa4,0xb0,0x99,0x92,0x82,0xf8,0x80,0x90};
unsigned int8 count=0;
void main()
{
set_tris_d(0x00);
output_d(0x00);
while(true)
{
for(count=0;count<10;count++)
{
output_d(ma7doan[count]);
delay_ms(500);
}
}
}

