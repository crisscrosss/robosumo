/*
The Resurrector - Robosumo source code

Credits:
junemist
artmacabre
circleline

Last updated - 2/12/2026
*/

#include <Adafruit_VL53L0X.h>

Adafruit_VL53L0X lox = Adafruit_VL53L0X();


//robsense is the value from the distance sensor
//xysensor is the boundary sensors, x=front or back , y=left or right
int robsense = 0;
int fleftsensor = 0;
int frightsensor = 0;
//int bsensor = 0;

//boundary detection variables (1 if the sensor is off the arena, 0 if the sensor is on the arena)
int fdet;
int rdet;
//int bdet;

//pin defs
int leftF = 5;
int rightF = 6;
int leftB = 4;
int rightB = 7;

unsigned long lastReadTime = 0;
const unsigned long TIMEOUT_MS = 50;

void setup() {
  pinMode(4, OUTPUT);
  pinMode(5, OUTPUT);
  pinMode(6, OUTPUT);
  pinMode(7, OUTPUT);
  pinMode(12, OUTPUT);
  digitalWrite(12, HIGH);
  lox.begin();
  Serial.begin(9600);
  }

void loop() {

  robsense = lox.readRange();
  fleftsensor = analogRead(A3);
  frightsensor = analogRead(A2);
  //bsensor = analogRead(A6);

  /*sensor code, determine if boundary sensors are above/below threshold values and
  set a variable that we pass into the scenario function later*/
  if(fleftsensor > 100){
    fdet = 1;
  }
  else{
    fdet = 0;
  }
  if(frightsensor > 100){
    rdet = 1;
  }
  else{
    rdet = 0;
  }

  //We originally planned for a back sensor, however due to space constraints we had to remove it. This was a bad idea in the long run. I've left in the commented out code blocks that would've originally taken advantage of this sensor for posterity.
  //if(bsensor > 200){
  //  bdet = 0;
  //}
  //else{
  //  bdet = 1;
  //}

  //debugging
  Serial.println(fleftsensor);
  Serial.println(frightsensor);
  //Serial.println(bsensor);

  //the IR time of flight sensor doesn't need special handling as it already outputs a distance in mm, so pass it straight into the function
  scenario(robsense, fdet, rdet);
  delay(1);
}

void scenario(int robsense, int fleftsensor, int frightsensor)
{

  //if the robot senses something,go forward
  if(robsense <= 1000 && fleftsensor == 0 && frightsensor == 0)
  {
    digitalWrite(leftF, HIGH);
    digitalWrite(rightF, HIGH);
    digitalWrite(leftB, LOW);
    digitalWrite(rightB, LOW);
  }

    
  //if senses nothing, spin
  else if(robsense > 1000 && fleftsensor == 0 && frightsensor == 0)
  {
    digitalWrite(leftF, LOW);
    digitalWrite(rightF, HIGH);
    //analogWrite(rightF, 100); -- PWM speed control was used for most of the bouts, however was disabled for the royal rumble. After what happened in the royal rumble I probably should've scrapped PWM speed control from the beginning, but oh well.
    digitalWrite(leftB, LOW);
    digitalWrite(rightB, LOW);
  }


  //if there is no robot in front but theres a boundary on the top sensors,reverse
  else if(robsense > 1000 && (fleftsensor == 1 || frightsensor == 1))
  {
    digitalWrite(leftF, LOW);
    digitalWrite(rightF, LOW);
    digitalWrite(leftB, HIGH);
    digitalWrite(rightB, HIGH);
    delay(300);
  }

    
//if there is no robot in front but theres a boundary on the bottom sensors,forward

  else if(robsense <= 1000 && (fleftsensor == 1 || frightsensor == 1))
  {
    digitalWrite(leftF, LOW);
    digitalWrite(rightF, LOW);
    digitalWrite(leftB, HIGH);
    digitalWrite(rightB, HIGH);
    delay(300);
  }

  //inputs don't make sense, panic!!
  else{
    digitalWrite(leftF, LOW);
    digitalWrite(rightF, HIGH);
    //analogWrite(rightF, 100); -- PWM speed control was used for most of the bouts, however was disabled for the royal rumble. After what happened in the royal rumble I probably should've scrapped PWM speed control from the beginning, but oh well.
    digitalWrite(leftB, LOW);
    digitalWrite(rightB, LOW);
  }
}
