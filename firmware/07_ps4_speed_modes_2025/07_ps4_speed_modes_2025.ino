// PS4 controller version with speed presets, U-turns and serial debug messages.

#include <PS4Controller.h>

// Vitesse des moteurs
int defaultSpeed = 190;
int Speed1 = 120;
int Speed2 = 150;
int Speed3 = 255;
int currentSpeed = defaultSpeed;

// Définition des broches
int L_PWM = 2, R_PWM = 4, R_EN = 5, L_EN = 18;
int L_PWM1 = 19, R_PWM1 = 21, R_EN1 = 25, L_EN1 = 33;

void setup() {
  Serial.begin(115200);
  PS4.attach(notify);
  PS4.begin("00:00:00:00:00:00");  // the MAC address paired with your controller

  Serial.println("Connexion en cours avec la manette PS4...");
 
  // Configuration des broches moteurs
  pinMode(L_PWM, OUTPUT);
  pinMode(L_EN, OUTPUT);
  pinMode(R_PWM, OUTPUT);
  pinMode(R_EN, OUTPUT);
  pinMode(L_PWM1, OUTPUT);
  pinMode(L_EN1, OUTPUT);
  pinMode(R_PWM1, OUTPUT);
  pinMode(R_EN1, OUTPUT);

  waitthere();
}

void loop() {
  if (!PS4.isConnected()) {
    Serial.println("Manette déconnectée. Arrêt des moteurs.");
    waitthere();
  }
}

// Fonction de gestion des événements PS4
void notify() {
  if (PS4.isConnected()) {
    Serial.println("Manette connectée !");
   
    if (PS4.Right()) {
      Serial.println("→ Droite");
      right();
    }
    if (PS4.Left()) {
      Serial.println("← Gauche");
      left();
    }
    if (PS4.Down()) {
      Serial.println("↓ Marche arrière");
      REV();
    }
    if (PS4.Up()) {
      Serial.println("↑ Avant");
      forward();
    }

    if (PS4.Square()) {
      Serial.println("↻ Demi-tour à droite");
      turnRight();
    }
    if (PS4.Circle()) {
      Serial.println("↺ Demi-tour à gauche");
      turnLeft();
    }

    if (PS4.L1()) {
      currentSpeed = Speed1;
      Serial.println("Vitesse : Lente");
    } else if (PS4.L2()) {
      currentSpeed = Speed2;
      Serial.println("Vitesse : Moyenne");
    } else if (PS4.R2()) {
      currentSpeed = Speed3;
      Serial.println("Vitesse : Maximale");
    } else {
      currentSpeed = defaultSpeed;
    }

    if (!PS4.Left() && !PS4.Right() && !PS4.Up() && !PS4.Down()) {
      Serial.println("Aucun mouvement détecté, arrêt des moteurs.");
      waitthere();
    }
  } else {
    Serial.println("Manette déconnectée !");
    waitthere();
  }
}

// Fonctions de mouvement
void forward() {
  analogWrite(R_PWM, currentSpeed);
  analogWrite(L_PWM, currentSpeed);
  analogWrite(R_PWM1, currentSpeed);
  analogWrite(L_PWM1, currentSpeed);
}

void left() {
  analogWrite(L_PWM, currentSpeed);
  analogWrite(R_PWM, 0);
  analogWrite(L_PWM1, currentSpeed);
  analogWrite(R_PWM1, 0);
}

void right() {
  analogWrite(L_PWM, 0);
  analogWrite(R_PWM, currentSpeed);
  analogWrite(L_PWM1, 0);
  analogWrite(R_PWM1, currentSpeed);
}

void REV() {
  analogWrite(R_PWM, 0);
  analogWrite(L_PWM, currentSpeed);
  analogWrite(R_PWM1, 0);
  analogWrite(L_PWM1, currentSpeed);
}

void turnRight() {
  analogWrite(R_PWM, 0);
  analogWrite(L_PWM, currentSpeed);
  analogWrite(R_PWM1, currentSpeed);
  analogWrite(L_PWM1, 0);
}

void turnLeft() {
  analogWrite(R_PWM, currentSpeed);
  analogWrite(L_PWM, 0);
  analogWrite(R_PWM1, 0);
  analogWrite(L_PWM1, currentSpeed);
}

void waitthere() {
  analogWrite(R_PWM, 0);
  analogWrite(L_PWM, 0);
  analogWrite(R_PWM1, 0);
  analogWrite(L_PWM1, 0);
}
