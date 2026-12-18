// Bench test: drive the BTS7960 motors from the serial monitor (z/q/s/d keys).

String cmd;

int defaultSpeed = 180;
int Speed1 = 50;
int Speed2 = 140;
int Speed3 = 220;
int increasedSpeed = 245;
int currentSpeed = defaultSpeed;

int L_PWM1 = 6;
int R_PWM1 = 9;
int R_EN1 = 7;
int L_EN1 = 8;

int L_PWM = 10;
int R_PWM = 11;
int R_EN = 4;
int L_EN = 5;

void setup() {
 Serial.begin(9600);
 Serial.println("Ready.");
 
     pinMode(L_PWM, OUTPUT);
    pinMode(L_EN, OUTPUT);
    pinMode(R_PWM, OUTPUT);
    pinMode(R_EN, OUTPUT);
    pinMode(L_PWM1, OUTPUT);
    pinMode(L_EN1, OUTPUT);
    pinMode(R_PWM1, OUTPUT);
    pinMode(R_EN1, OUTPUT);
    

    digitalWrite(L_PWM, LOW);
    digitalWrite(L_EN, HIGH);
    digitalWrite(R_PWM, LOW);
    digitalWrite(R_EN, HIGH);
    digitalWrite(L_PWM1, LOW);
    digitalWrite(L_EN1, HIGH);
    digitalWrite(R_PWM1, LOW);
    digitalWrite(R_EN1, HIGH);
  
  
Serial.println("bouton de commande(d:droit,q:guauche,z:avant,s:arriere)");
}

void loop() {
  if(Serial.available())
  {
    cmd=Serial.readStringUntil('\n');
    cmd.trim();
    if(cmd=="z")
    {
      forward();
    }
    else if(cmd.equals("s"))
    {
      REV();
    }
    else if(cmd.equals("q"))
    {
     left();
    }
    else if(cmd.equals("d"))
    {
     right();
    }
    
    else 
    {
      
       waitthere();
    }
    
    }
   }

   void left() {
  
  Serial.println("left");
    analogWrite(L_PWM,currentSpeed );
    digitalWrite(R_PWM, 0); 
    analogWrite(L_PWM1,currentSpeed );
    digitalWrite(R_PWM1, 0);

  
}

void right() {
  
    Serial.println("right");
    analogWrite(R_PWM, 0);
    analogWrite(L_PWM, currentSpeed);
    analogWrite(R_PWM1, 0);
    analogWrite(L_PWM1, currentSpeed); 
}
void REV() {
  
  Serial.println("rev");
  analogWrite(L_PWM1, currentSpeed);
  analogWrite(R_PWM1, 0);
  analogWrite(R_PWM, currentSpeed);
  analogWrite(L_PWM, 0);

}
void forward() {
   
    Serial.println("forward");
    analogWrite(R_PWM, 0);
    analogWrite(L_PWM, currentSpeed);
    analogWrite(L_PWM1, 0);
    analogWrite(R_PWM1, currentSpeed);
}
void waitthere() {
  Serial.println("stop");
  analogWrite(R_PWM, 0);
  analogWrite(L_PWM, 0);
  analogWrite(R_PWM1, 0);
  analogWrite(L_PWM1, 0);
 
}
void rightsol() {
    //Serial.println("right");
    Serial.println("forward");
    analogWrite(R_PWM, 0);
    analogWrite(L_PWM, currentSpeed);
    analogWrite(R_PWM1, 0);
    analogWrite(L_PWM1, currentSpeed/2);
    
}
void leftsol() {
    //Serial.println("right");
    Serial.println("forward");
    analogWrite(R_PWM, 0);
    analogWrite(L_PWM, currentSpeed/2);
    analogWrite(R_PWM1, 0);
    analogWrite(L_PWM1, currentSpeed);
   }
