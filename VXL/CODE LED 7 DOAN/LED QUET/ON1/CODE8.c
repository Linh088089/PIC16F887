#INCLUDE<16F887.H>
#FUSES HS,PUT
#USE DELAY(CLOCK=20M)
#DEFINE DT PIN_B0
#DEFINE DP PIN_B1
#DEFINE INC PIN_B2
UNSIGNED INT8 X=0X3C;
UNSIGNED INT8 MODE=3;
VOID MAIN()
{
SET_TRIS_D(0);
SET_TRIS_B(0XFF);
OUTPUT_D(0X3C);
WHILE(TRUE)
{
if(!input(DT)) {
   delay_ms(50);              
   rotate_left(&X, 1);        
   output_d(X);              
   while(!input(DT));         
   delay_ms(50);
}
if(!input(DP)) {
   delay_ms(50);              
   rotate_RIGHT(&X, 1);        
   output_d(X);              
   while(!input(DT));         
   delay_ms(50);
}
IF(!INPUT(INC))
{
DELAY_MS(50);
X=~X;
output_d(X);
WHILE(!INPUT(INC));
DELAY_MS(50);
}
}
}
