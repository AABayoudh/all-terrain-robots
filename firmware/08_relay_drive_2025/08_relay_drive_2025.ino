// Relay-based drive for a robot without PWM drivers.

#include <Ps3Controller.h>

#define EN1 13
#define EN2 12

#define EN3 14
#define EN4 27


void go()
{
  digitalWrite(EN1,LOW);
  digitalWrite(EN2,HIGH);
  digitalWrite(EN3,HIGH);
  digitalWrite(EN4,LOW);
 /* 
  digitalWrite(EN1,HIGH);
  digitalWrite(EN2,LOW);
  digitalWrite(EN3,HIGH);
  digitalWrite(EN4,LOW);
  */
}

void behind()
{
  digitalWrite(EN1,HIGH);
  digitalWrite(EN2,LOW);
  digitalWrite(EN3,LOW);
  digitalWrite(EN4,HIGH);
  
  /* 
  digitalWrite(EN1,LOW);
  digitalWrite(EN2,HIGH);
  digitalWrite(EN3,LOW);
  digitalWrite(EN4,HIGH);
  */
}

void left()
{
  digitalWrite(EN1,HIGH);
  digitalWrite(EN2,LOW);
  digitalWrite(EN3,HIGH);
  digitalWrite(EN4,LOW);
  /* 
  digitalWrite(EN1,HIGH);
  digitalWrite(EN2,LOW);
  digitalWrite(EN3,LOW);
  digitalWrite(EN4,HIGH);
  */
}

void right()
{
  digitalWrite(EN1,LOW);
  digitalWrite(EN2,HIGH);
  digitalWrite(EN3,LOW);
  digitalWrite(EN4,HIGH);
  /* 
  digitalWrite(EN1,LOW);
  digitalWrite(EN2,HIGH);
  digitalWrite(EN3,HIGH);
  digitalWrite(EN4,LOW);
  */
}

void sleep()
{

  digitalWrite(EN1,LOW);
  digitalWrite(EN2,LOW);
  digitalWrite(EN3,LOW);
  digitalWrite(EN4,LOW);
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

}

void setup()
{

    Ps3.attach(notify);
    Ps3.begin("00:00:00:00:00:00");  // the MAC address paired with your controller

   

  pinMode(EN1,OUTPUT);
  pinMode(EN2,OUTPUT);
  pinMode(EN3,OUTPUT);
  pinMode(EN4,OUTPUT);

  digitalWrite(EN1,LOW);
  digitalWrite(EN2,LOW);
  digitalWrite(EN3,LOW);
  digitalWrite(EN4,LOW);

}

void loop()
{
    if(!Ps3.isConnected())
return;
}
