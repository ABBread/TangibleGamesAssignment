#include <Servo.h>

enum galleryStates{
  STATE_IDLE,
  STATE_ACTIVE
};

Servo targetServo1, targetServo2, targetServo3, targetServo4;

int LDR1value, LDR2value, LDR3value, LDR4value;

bool servoFlippedDown1, servoFlippedDown2, servoFlippedDown3, servoFlippedDown4 = false;
unsigned long timerStart1, timerStart2, timerStart3, timerStart4;
unsigned long timerDuration1, timerDuration2, timerDuration3, timerDuration4 = 3000;


void setup() {
  Serial.begin(9600);

  targetServo1.attach(2);
  targetServo2.attach(3);
  targetServo3.attach(4);
  targetServo4.attach(5);

  pinMode(A0, INPUT);
  pinMode(A1, INPUT);
  pinMode(A2, INPUT);
  pinMode(A3, INPUT);


}



void loop() {
  LDR1value = analogRead(A0);
  LDR2value = analogRead(A1);
  LDR3value = analogRead(A2);
  LDR4value = analogRead(A3);

  //targetServo1.write(90);
  //targetServo2.write(90);
  //targetServo3.write(90);
  //targetServo4.write(90);


  standeeManagement(LDR1value, targetServo1, servoFlippedDown1, timerStart1, timerDuration1);
  standeeManagement(LDR2value, targetServo2, servoFlippedDown2, timerStart2, timerDuration2);
  standeeManagement(LDR3value, targetServo3, servoFlippedDown3, timerStart3, timerDuration3);
  standeeManagement(LDR4value, targetServo4, servoFlippedDown4, timerStart4, timerDuration4);
}


void standeeManagement(int LDRvalue, Servo targetServo, bool& servoFlippedDown, unsigned long& timerStart, unsigned long& timerDuration){

  if (LDRvalue >= 900){
    if (!servoFlippedDown){
      timerStart = millis();
      targetServo.write(0);
      timerDuration = random(1000, 4000);
      servoFlippedDown = true;
    }
    
  }

  if ((timerStart + timerDuration)<= millis()){
    
    targetServo.write(90);
    servoFlippedDown = false;
  }

}