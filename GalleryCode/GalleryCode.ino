#include <Servo.h>

enum galleryStates{
  STATE_IDLE,
  STATE_ACTIVE
};

Servo targetServo1, targetServo2, targetServo3, targetServo4;

int LDR1value, LDR2value, LDR3value, LDR4value;

bool servoFlippedDown1, servoFlippedDown2 = false;
unsigned long timerStart1, timerStart2;
unsigned long timerDuration1, timerDuration2 = 3000;


void setup() {
  Serial.begin(9600);

  targetServo1.attach(2);
  targetServo2.attach(3);
  targetServo3.attach(4);
  targetServo4.attach(5);

  pinMode(A0, INPUT);
  pinMode(A1, INPUT);

  targetServo1.write(0);
  targetServo2.write(0);
  targetServo3.write(0);
  targetServo4.write(0);
}



void loop() {

  LDR1value = analogRead(A0);
  LDR2value = analogRead(A1);

  standeeManagement(LDR1value, targetServo1, servoFlippedDown1, timerStart1, timerDuration1);
  //standeeManagement(LDR2value, targetServo2, servoFlippedDown2, timerStart2, timerDuration2);
}



void standeeManagement(int LDRvalue, Servo targetServo, bool& servoFlippedDown, unsigned long& timerStart, unsigned long& timerDuration){

  if (LDRvalue >= 900){
    if (!servoFlippedDown){
      timerStart = millis();
      targetServo.write(0);
      timerDuration = random(5000);
      servoFlippedDown = true;
    }
    
  }

  if ((timerStart + timerDuration)<= millis()){
    
    targetServo.write(180);
    servoFlippedDown = false;
  }

}