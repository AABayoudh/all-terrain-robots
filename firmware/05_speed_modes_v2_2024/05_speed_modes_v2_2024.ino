// Five speed levels on L1/L2/R1/R2/triangle and soft turns (one side at half speed).

#include <Ps3Controller.h>

int defaultSpeed = 180;
int Speed1 = 100;
int Speed2 = 140;
int Speed3 = 200;
int Speed4 = 60;
int increasedSpeed = 245;
int currentSpeed = defaultSpeed;
// Définition des broches pour les moteurs
int L_PWM = 13;
int R_PWM = 12;
int R_EN = 14;
int L_EN = 27; 

int L_PWM1 = 26;
int R_PWM1 = 25;
int R_EN1 = 33;
int L_EN1 = 32;
void setup(){
    Serial.begin(115200);
    Ps3.begin("00:00:00:00:00:00");  // the MAC address paired with your controller 
    Serial.println("Ready.");
    
    // Configuration des broches pour le contrôle des moteurs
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
  
}

void loop()
{
    if (Ps3.data.button.r2) {
       
    currentSpeed = increasedSpeed;
  }  
  
  else if (Ps3.data.button.r1) {
    
    currentSpeed = Speed3;
  } 
  
  else  if (Ps3.data.button.l2) {
   
    currentSpeed = Speed2;
  }
  
  else  if (Ps3.data.button.l1) {
   
    currentSpeed = Speed1;
  } 
  else  if (Ps3.data.button.triangle) {
   
    currentSpeed = Speed4;
  } 
  
  else {
    
    currentSpeed = defaultSpeed;
  }
    if(Ps3.isConnected()){

        if( Ps3.data.button.up ){
            forward();   
        }
        else if( Ps3.data.button.down ){
            REV();
        }
        else if( Ps3.data.button.left ){
            left();
        }
        else if( Ps3.data.button.right ){
            right();
        }
        else if(Ps3.data.button.circle)
        {rightsol();}
        else if(Ps3.data.button.square)
        {leftsol();}
       else 
            waitthere();
    }
}

// Fonction de déplacement vers l'avant
void forward() {
 
    Serial.println("forward");
    analogWrite(R_PWM, 0);
    analogWrite(L_PWM, currentSpeed);
    analogWrite(R_PWM1, currentSpeed);
    analogWrite(L_PWM1, 0);
    
}
void left() {
  //Serial.println("rev");
  Serial.println("left");
    analogWrite(R_PWM,currentSpeed );
    digitalWrite(L_PWM, 0);  // Si nécessaire pour activer le moteur gauche
    analogWrite(R_PWM1, currentSpeed);
    digitalWrite(L_PWM1, 0);  // Si nécessaire pour activer le moteur droit

}

void right() {
  //Serial.println("forward");
    Serial.println("right");
    analogWrite(R_PWM, 0);
    analogWrite(L_PWM, currentSpeed);
      analogWrite(R_PWM1, 0);
    analogWrite(L_PWM1, currentSpeed);
  

}
void REV() {
  //Serial.println("left");
  Serial.println("rev");
  analogWrite(R_PWM, currentSpeed);
  analogWrite(L_PWM, 0);
  analogWrite(R_PWM1, 0);
  analogWrite(L_PWM1, currentSpeed);
  
}
void waitthere() {
  Serial.println("stop");
  analogWrite(R_PWM, 0);
  analogWrite(L_PWM, 0);
  analogWrite(R_PWM1, 0);
  analogWrite(L_PWM1, 0);
}
void rightsol() {
    Serial.println("forward");
    analogWrite(R_PWM, 0);
    analogWrite(L_PWM, currentSpeed);
    analogWrite(L_PWM1, 0);
    analogWrite(R_PWM1, currentSpeed/2);
    
}
void leftsol() {
    Serial.println("forward");
    analogWrite(R_PWM, 0);
    analogWrite(L_PWM, currentSpeed/2);
    analogWrite(L_PWM1, 0);
    analogWrite(R_PWM1, currentSpeed);

}