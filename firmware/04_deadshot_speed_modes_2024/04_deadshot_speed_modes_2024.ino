// DEAD-SHOT: PWM speed modes on the face buttons, motors stop when the controller disconnects.

#include <Ps3Controller.h>

#define LPMW1 12
#define RPMW1 13

#define LPMW2 27
#define RPMW2 14

int m=255,l=255,r=255;

void behind()
{
  analogWrite(RPMW1,r);
  analogWrite(LPMW1,0);
  analogWrite(RPMW2,l);
  analogWrite(LPMW2,0);
}

void go()
{
  analogWrite(RPMW1,0);
  analogWrite(LPMW1,r);
  analogWrite(RPMW2,0);
  analogWrite(LPMW2,l);
}

void left()
{

  analogWrite(RPMW1,r);
  analogWrite(LPMW1,0);
  analogWrite(RPMW2,0);
  analogWrite(LPMW2,l);
}

void right()
{

  analogWrite(RPMW1,0);
  analogWrite(LPMW1,r);
  analogWrite(RPMW2,l);
  analogWrite(LPMW2,0);
}

void stopp()
{

  analogWrite(RPMW1,0);
  analogWrite(LPMW1,0);
  analogWrite(RPMW2,0);
  analogWrite(LPMW2,0);
}

void notify()
{
  if( Ps3.event.button_down.up && Ps3.event.button_down.right)
  {
    r=0; l=255;
    go();
  }

  if( Ps3.event.button_down.up && Ps3.event.button_down.left)
  {
    r=255; l=0;
    go();
  }

  if( Ps3.event.button_down.up && Ps3.event.button_down.right)
  {
    l=255; r=0;
    behind();
  }

  if( Ps3.event.button_down.up && Ps3.event.button_down.right)
  {
    r=0; l=255;
    behind();
  }




  
  if( Ps3.event.button_down.up )
  {
    go();
  }
         
  if( Ps3.event.button_up.up )
         stopp();
         
  if( Ps3.event.button_down.right )
  {
    right();
  }
         
  if( Ps3.event.button_up.right )
         stopp();

  if( Ps3.event.button_down.down )
  {
    behind();
  }
         
  if( Ps3.event.button_up.down )
         stopp();

  if( Ps3.event.button_down.left )
  {
    left();
  }
         
  if( Ps3.event.button_up.left )
         stopp();

       

  if( Ps3.event.button_down.cross )
        {
        r=175;
        l=175;
        } 


  if( Ps3.event.button_down.triangle )
        {
        r=255;
        l=255;
        } 
   
}

void setup()
{
    Ps3.attach(notify);
    Ps3.begin("00:00:00:00:00:00");  // the MAC address paired with your controller
 
  pinMode(RPMW1,OUTPUT);
  pinMode(LPMW1,OUTPUT);
  pinMode(RPMW2,OUTPUT);
  pinMode(LPMW2,OUTPUT);

  digitalWrite(RPMW1,LOW);
  digitalWrite(LPMW1,LOW);
  digitalWrite(RPMW2,LOW);
  digitalWrite(LPMW2,LOW);

}

void loop()
{
    if(!Ps3.isConnected())
    {
      stopp();
      return;
    }
}
