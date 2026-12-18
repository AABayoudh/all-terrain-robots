// Switch to BTS7960 high-current drivers (R/L PWM + enables) for the 300 RPM gear motors.

#include <Ps3Controller.h>

#define RPMW1 12
#define LPMW1 13

#define REN1 14
#define LEN1 27


#define RPMW2 26
#define LPMW2 25

#define REN2 33
#define LEN2 32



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

void sleep()
{

  analogWrite(RPMW1,0);
  analogWrite(LPMW1,0);
  analogWrite(RPMW2,0);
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
        return;


}
