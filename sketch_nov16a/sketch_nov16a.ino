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
int bsensor = 0;

//boundary detection variables (1 if the sensor is off the arena, 0 if the sensor is on the arena)
int fdet;
int rdet;
int bdet;

//pin defs
int leftF;
int rightF;
int leftB;
int rightB;

void setup() {
  pinMode(4, OUTPUT);
  pinMode(5, OUTPUT);
  pinMode(6, OUTPUT);
  pinMode(7, OUTPUT);
  lox.startRangeContinuous();
}

void loop() {
  robsense = lox.readRange();
  fleftsensor = analogRead(A3);
  frightsensor = analogRead(A2);
  bsensor = analogRead(A6);

  /*sensor code, determine if boundary sensors are above/below threshold values and
  set a variable that we pass into the scenario function later*/
  if(fleftsensor > 200){
    fdet = 0;
  }
  else{
    fdet = 1;
  }
  if(frightsensor > 200){
    rdet = 0;
  }
  else{
    fdet = 1;
  }
  if(bsensor > 200){
    bdet = 0;
  }
  else{
    bdet = 1;
  }

  scenario(robsense, fdet, rdet, bdet);
  delay(1);
}

void scenario(int robsense, int fleftsensor, int frightsensor, int bsensor)
{

  //if the robot senses something,go forward
  if(robsense <= 1000 && fleftsensor == 0 && frightsensor == 0 && bsensor == 0)
  {
    digitalWrite(leftF, HIGH);
    digitalWrite(rightF, HIGH);
    digitalWrite(leftB, LOW);
    digitalWrite(rightB, LOW);
  }

    
  //if senses nothing, spin
  if(robsense > 1000 && fleftsensor == 0 && frightsensor == 0 && bsensor == 0)
  {
    digitalWrite(leftF, LOW);
    digitalWrite(rightF, HIGH);
    digitalWrite(leftB, LOW);
    digitalWrite(rightB, LOW);
  }


  //if there is no robot in front but theres a boundary on the top sensors,reverse
  if(robsense > 1000 && (fleftsensor == 1 || frightsensor == 1) && bsensor ==  0)
  {
    digitalWrite(leftF, LOW);
    digitalWrite(rightF, LOW);
    digitalWrite(leftB, HIGH);
    digitalWrite(rightB, HIGH);
    delay(1000)
  }

    
//if there is no robot in front but theres a boundary on the bottom sensors,forward
  if(robsense > 1000 && (fleftsensor == 0 || frightsensor == 0) && brightsensor == 1)
  {
    digitalWrite(leftF, HIGH;
    digitalWrite(rightF, HIGH);
    digitalWrite(leftB, LOW);
    digitalWrite(rightB, LOW);
    delay(1000)
  }  
    
}
