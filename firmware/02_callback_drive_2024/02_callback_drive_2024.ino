// Event callback (Ps3.attach) instead of polling in loop(); on/off drive.

#include <Ps3Controller.h>

#define right1 14
#define right2 27

#define left1 25
#define left2 26

void go()
{
  digitalWrite(right1,HIGH);
  digitalWrite(right2,LOW);
  digitalWrite(left1,HIGH);
  digitalWrite(left2,LOW);
}

void behind()
{
  digitalWrite(right1,LOW);
  digitalWrite(right2,HIGH);
  digitalWrite(left1,LOW);
  digitalWrite(left2,HIGH);
}

void left()
{

  digitalWrite(right1,LOW);
  digitalWrite(right2,HIGH);
  digitalWrite(left1,HIGH);
  digitalWrite(left2,LOW);
}

void right()
{

  digitalWrite(right1,HIGH);
  digitalWrite(right2,LOW);
  digitalWrite(left1,LOW);
  digitalWrite(left2,HIGH);
}

void sleep()
{

  digitalWrite(right1,LOW);
  digitalWrite(right2,LOW);
  digitalWrite(left1,LOW);
  digitalWrite(left2,LOW);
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

    
  pinMode(right1,OUTPUT);
  pinMode(right2,OUTPUT);
  pinMode(left1,OUTPUT);
  pinMode(left2,OUTPUT);

  digitalWrite(right1,LOW);
  digitalWrite(right2,LOW);
  digitalWrite(left1,LOW);
  digitalWrite(left2,LOW);
}

void loop()
{
    if(!Ps3.isConnected())
        return;


}
