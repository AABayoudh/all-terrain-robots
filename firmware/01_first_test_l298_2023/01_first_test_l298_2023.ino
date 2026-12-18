// First drive test (2023, with Rayen ElGhozzi): L298 driver, PS3 controller, full speed on the D-pad.

// By Bayoudh Amen Allah / ElGhozzi Rayen 2023 - First test "Tout Terrain"
//========================================================================

#include <Ps3Controller.h>

#define right_speed 12
#define right1 14
#define right2 27

#define left_speed 33
#define left1 25
#define left2 26

void setup() {

  Ps3.begin("00:00:00:00:00:00");  // the MAC address paired with your controller

  pinMode(right_speed,OUTPUT);
  pinMode(right1,OUTPUT);
  pinMode(right2,OUTPUT);
  pinMode(left_speed,OUTPUT);
  pinMode(left1,OUTPUT);
  pinMode(left2,OUTPUT);

  digitalWrite(right1,LOW);
  digitalWrite(right2,LOW);
  digitalWrite(left1,LOW);
  digitalWrite(left2,LOW);
  analogWrite(right_speed, 0);
  analogWrite(left_speed, 0);

}

void go()
{
  analogWrite(right_speed, 255);
  analogWrite(left_speed, 255);
  digitalWrite(right1,HIGH);
  digitalWrite(right2,LOW);
  digitalWrite(left1,HIGH);
  digitalWrite(left2,LOW);
}

void behind()
{
  analogWrite(right_speed, 255);
  analogWrite(left_speed, 255);
  digitalWrite(right1,LOW);
  digitalWrite(right2,HIGH);
  digitalWrite(left1,LOW);
  digitalWrite(left2,HIGH);
}

void left()
{
  analogWrite(right_speed, 255 );
  analogWrite(left_speed, 255);
  digitalWrite(right1,LOW);
  digitalWrite(right2,HIGH);
  digitalWrite(left1,HIGH);
  digitalWrite(left2,LOW);
}

void right()
{
  analogWrite(right_speed, 255);
  analogWrite(left_speed, 255);
  digitalWrite(right1,HIGH);
  digitalWrite(right2,LOW);
  digitalWrite(left1,LOW);
  digitalWrite(left2,HIGH);
}

void sleep()
{
  analogWrite(right_speed, 0);
  analogWrite(left_speed, 0);
  digitalWrite(right1,LOW);
  digitalWrite(right2,LOW);
  digitalWrite(left1,LOW);
  digitalWrite(left2,LOW);
}



void loop() {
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
