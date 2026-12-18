// Diagonal moves from button combinations and pivot turns proportional to the analog L2/R2 triggers.

#include <Ps3Controller.h>

#define LPMW1 33
#define RPMW1 32

#define REN1 27
#define LEN1 26


#define LPMW2 25
#define RPMW2 13

#define REN2 14
#define LEN2 12



void go()
{
  analogWrite(RPMW1,255);
  analogWrite(LPMW1,0);
  analogWrite(RPMW2,255);
  analogWrite(LPMW2,0);
}

void behind()
{
  analogWrite(RPMW1,0);
  analogWrite(LPMW1,255);
  analogWrite(RPMW2,0);
  analogWrite(LPMW2,255);
}

void left()
{

  analogWrite(RPMW1,255);
  analogWrite(LPMW1,0);
  analogWrite(RPMW2,0);
  analogWrite(LPMW2,255);
}

void right()
{

  analogWrite(RPMW1,0);
  analogWrite(LPMW1,255);
  analogWrite(RPMW2,255);
  analogWrite(LPMW2,0);
}

void ymiintoul(){
  analogWrite(RPMW1,0);
  analogWrite(LPMW1,0);
  analogWrite(RPMW2,255);
  analogWrite(LPMW2,0);
}


void ysaartoul(){
  analogWrite(RPMW1,255);
  analogWrite(LPMW1,0);
  analogWrite(RPMW2,0);
  analogWrite(LPMW2,0);
}


void ymiinlteli(){
  analogWrite(RPMW1,0);
  analogWrite(LPMW1,0);
  analogWrite(RPMW2,0);
  analogWrite(LPMW2,255);
}


void ysaarlteli(){
  analogWrite(RPMW1,0);
  analogWrite(LPMW1,255);
  analogWrite(RPMW2,0);
  analogWrite(LPMW2,0);
}

void sleep()
{

  analogWrite(RPMW1,0);
  analogWrite(LPMW1,0);
  analogWrite(RPMW2,0);
  analogWrite(LPMW2,0);
}

void LDEAD(int i){
  analogWrite(RPMW1,i);
  analogWrite(LPMW1,0);
  
  analogWrite(RPMW2,0);
  analogWrite(LPMW2,i);
}

void RDEAD(int i){
  analogWrite(RPMW1,0);
  analogWrite(LPMW1,i);
  
  analogWrite(RPMW2,i);
  analogWrite(LPMW2,0);
}


void notify()
{
  if( Ps3.event.button_down.up )
         go();
  if( Ps3.event.button_up.up )
         sleep();
         
  if( Ps3.event.button_down.right )
         right();
  if( Ps3.event.button_up.right )
         sleep();

  if( Ps3.event.button_down.down )
         behind();
  if( Ps3.event.button_up.down )
         sleep();

  if( Ps3.event.button_down.left )
         left();
  if( Ps3.event.button_up.left )
         sleep();

  if( Ps3.event.button_down.up && Ps3.event.button_down.right)
         ymiintoul();
  if( Ps3.event.button_up.up && Ps3.event.button_up.right)
         sleep();

  if( Ps3.event.button_down.up && Ps3.event.button_down.left )
         ysaartoul();
  if( Ps3.event.button_up.up && Ps3.event.button_up.left)
         sleep();       
         

  if( Ps3.event.button_down.down && Ps3.event.button_down.right)
         ymiinlteli();
  if( Ps3.event.button_up.down && Ps3.event.button_up.right)
         sleep();       

  if( Ps3.event.button_down.down && Ps3.event.button_down.left )
         ysaarlteli();
  if( Ps3.event.button_up.down && Ps3.event.button_up.left)
         sleep();              
                
  if( abs(Ps3.event.analog_changed.button.l2) )
       LDEAD(Ps3.data.analog.button.l2);

   if( abs(Ps3.event.analog_changed.button.r2) )
       RDEAD(Ps3.data.analog.button.r2);
      
}

void setup()
{

    Ps3.attach(notify);
    Ps3.begin("00:00:00:00:00:00");  // the MAC address paired with your controller

    
  pinMode(RPMW1,OUTPUT);
  pinMode(LPMW1,OUTPUT);
  pinMode(REN1,OUTPUT);
  pinMode(LEN1,OUTPUT);
  pinMode(RPMW2,OUTPUT);
  pinMode(LPMW2,OUTPUT);
  pinMode(REN2,OUTPUT);
  pinMode(LEN2,OUTPUT);

  analogWrite(RPMW1,0);
  analogWrite(LPMW1,0);
  analogWrite(RPMW2,0);
  analogWrite(LPMW2,0);
  digitalWrite(REN1,HIGH);
  digitalWrite(LEN1,HIGH);
  digitalWrite(REN2,HIGH);
  digitalWrite(LEN2,HIGH);

}

void loop()
{
    if(!Ps3.isConnected())
    {
      return;
      sleep();
    }
        

}
