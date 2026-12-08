#include <Servo.h>
#include <LiquidCrystal_I2C.h>

enum galleryStates{
  STATE_IDLE,
  STATE_ACTIVE,
  STATE_COMPLETE
};

galleryStates currentState = STATE_ACTIVE;

LiquidCrystal_I2C lcd(0x27, 16, 2);
int score = 0;

Servo targetServo1, targetServo2, targetServo3, targetServo4;

int LDR1value, LDR2value, LDR3value, LDR4value;

bool servoFlippedDown1, servoFlippedDown2, servoFlippedDown3, servoFlippedDown4 = false;
unsigned long timerStart1, timerStart2, timerStart3, timerStart4;
unsigned long timerDuration1, timerDuration2, timerDuration3, timerDuration4 = 3000;

bool playerHasAmmo = true;
unsigned long completeTimerDuration = 5000;
unsigned long completeTimerStart;
bool completeTimerStarted = false;


void setup() {
  Serial.begin(9600);

  lcd.init();
  lcd.backlight();


  targetServo1.attach(2);
  targetServo2.attach(3);
  targetServo3.attach(4);
  targetServo4.attach(5);

  pinMode(A0, INPUT);
  pinMode(A1, INPUT);
  pinMode(A2, INPUT);
  pinMode(A3, INPUT);

  pinMode(13, INPUT);
}



void loop() {
  lcdManagement();

  switch(currentState){
    case STATE_IDLE:
      break;
    case STATE_ACTIVE:
      activeBehaviour();
      break;
    case STATE_COMPLETE:
      completeBehaviour();
      break;
  }

  
}


void activeBehaviour(){

  if(digitalRead(13) == HIGH){
    playerHasAmmo = false;
  }

  if(playerHasAmmo){
    LDR1value = analogRead(A0);
    LDR2value = analogRead(A1);
    LDR3value = analogRead(A2);
    LDR4value = analogRead(A3);

    standeeManagement(LDR1value, targetServo1, servoFlippedDown1, timerStart1, timerDuration1);
    standeeManagement(LDR2value, targetServo2, servoFlippedDown2, timerStart2, timerDuration2);
    standeeManagement(LDR3value, targetServo3, servoFlippedDown3, timerStart3, timerDuration3);
    standeeManagement(LDR4value, targetServo4, servoFlippedDown4, timerStart4, timerDuration4);
  }
  else{
    currentState = STATE_COMPLETE;
    lcd.clear();
  }
}

void completeBehaviour(){
  if(!completeTimerStarted){
    completeTimerStart = millis();
    completeTimerStarted = true;
  }


  if(millis() > completeTimerStart + completeTimerDuration){
    currentState = STATE_ACTIVE;
    playerHasAmmo = true;
    completeTimerStarted = false;
    score = 0;
    lcd.clear();
  }
  
}


void standeeManagement(int LDRvalue, Servo targetServo, bool& servoFlippedDown, unsigned long& timerStart, unsigned long& timerDuration){

  if (LDRvalue >= 900){
    if (!servoFlippedDown){
      timerStart = millis();
      targetServo.write(0);
      timerDuration = random(1000, 4000);
      score++;
      servoFlippedDown = true;
    }
    
  }

  if ((timerStart + timerDuration)<= millis()){
    
    targetServo.write(90);
    servoFlippedDown = false;
  }

}


void lcdManagement(){

  switch (currentState){
    case STATE_IDLE:
      break;
    case STATE_ACTIVE:
      lcd.setCursor(5, 0);
      lcd.print("ACTIVE");
      break;
    case STATE_COMPLETE:
      lcd.setCursor(4, 0);
      lcd.print("COMPLETE");
      break;
  }

  lcd.setCursor(4,1);
  lcd.print("score: ");
  lcd.setCursor(11, 1);
  lcd.print(score);

}

