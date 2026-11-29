#include <Adafruit_VL53L0X.h>
#include <vl53l0x_api.h>
#include <vl53l0x_api_calibration.h>
#include <vl53l0x_api_core.h>
#include <vl53l0x_api_ranging.h>
#include <vl53l0x_api_strings.h>
#include <vl53l0x_def.h>
#include <vl53l0x_device.h>
#include <vl53l0x_i2c_platform.h>
#include <vl53l0x_interrupt_threshold_settings.h>
#include <vl53l0x_platform.h>
#include <vl53l0x_platform_log.h>
#include <vl53l0x_tuning.h>
#include <vl53l0x_types.h>

Adafruit_VL53L0X lox = Adafruit_VL53L0X();


//robsense is the value from the distance sensor
//xysensor is the boundary sensors, x=front or back , y=left or right
int robsense = 0;
int fleftsensor = 0;
int frightsensor = 0;
int bleftsensor = 0;
int brightsensor = 0;

void setup() {
  pinMode(4, OUTPUT);
  pinMode(5, OUTPUT);
  pinMode(6, OUTPUT);
  pinMode(7, OUTPUT);
  lox.startRangeContinuous();
}

void loop() {
  robsense = lox.readRange();
  fleftsensor = analogRead(A2);
  frightsensor = analogRead(A3);
  bleftsensor = analogRead(A6);
  brightsensor = analogRead(A7);

  scenario(robsense, fleftsensor, frightsensor, bleftsensor, brightsensor);
  delay(1);
}

void scenario(int robsense, int fleftsensor, int frightsensor, int bleftsensor, int brightsensor){

  //if the robot senses something,go forward
  if(robsense <= 1000 && fleftsensor == [low] && frightsensor == [low] && bleftsensor == [low] && brightsensor == [low])
  {
    digitalWrite(leftF, HIGH);
    digitalWrite(rightF, HIGH);
    digitalWrite(leftB, LOW);
    digitalWrite(rightB, LOW);
  }

    
  //if senses nothing, spin
  if(robsense > 1000 && fleftsensor == [low] && frightsensor == [low] && bleftsensor == [low] && brightsensor == [low])
  {
    digitalWrite(leftF, LOW);
    digitalWrite(rightF, HIGH);
    digitalWrite(leftB, LOW);
    digitalWrite(rightB, LOW);
  }


  //if there is no robot in front but theres a boundary on the top sensors,reverse
  if(robsense > 1000 && (fleftsensor == [high] || frightsensor == [high]) && bleftsensor == [low] && brightsensor == [low])
  {
    digitalWrite(leftF, LOW);
    digitalWrite(rightF, LOW);
    digitalWrite(leftB, HIGH);
    digitalWrite(rightB, HIGH);
    delay(1000)
  }

    
//if there is no robot in front but theres a boundary on the bottom sensors,forward
  if(robsense > 1000 && (fleftsensor == [low] || frightsensor == [low]) && bleftsensor == [high] && brightsensor == [high])
  {
    digitalWrite(leftF, HIGH;
    digitalWrite(rightF, HIGH);
    digitalWrite(leftB, LOW);
    digitalWrite(rightB, LOW);
    delay(1000)
  }  
    
}
