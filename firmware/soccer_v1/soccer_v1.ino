#include <Servo.h>

const int ppmPin = 2;       // PPM input
const int numChannels = 8;
volatile unsigned int channels[numChannels]; // store PPM channel values
volatile int channelIndex = 0;
volatile unsigned long lastTime = 0;

// Output pins for motors
const int ForwordPinLaft  = 11;  
const int ForwordPinRight = 9;

const int BackwordPinLaft = 10;
const int BackwordPinRight= 6;

int speed;
int leftpwm;
int rightpwm;
int c1, c2, c3, c4;

// Servo objects to generate PWM
Servo motorLeft;
Servo motorRight;



void setup() {
  Serial.begin(9600);
  pinMode(ppmPin, INPUT);
  attachInterrupt(digitalPinToInterrupt(ppmPin), ppmISR, CHANGE); // PPM ISR

}

void loop() {
  static unsigned long lastPrint = 0;
  if (millis() - lastPrint > 20) {  // every PPM frame (~20ms)
    lastPrint = millis();

    // Read selected channels
    c1 = channels[1]; // steering
    c2 = channels[3]; // forward/backward
    c3 = channels[5]; // speed
    c4 = channels[7];

    int up = c2 - 1100;
    int down = 1080 - c2;
    int right_1 = c1 - 1100;
    int left_1 = 1080 - c1;


    int speedup = map((up+c3+100), 600, 2100, 0, 255);
    int speeddown = map((down+c3+100),600,2100,0,255);

    speedup = speedup - 80;
    speeddown = speeddown -80;

    int left = map(right_1,0,590,0,speedup);
    int right = map(left_1,0,590,0,speedup);
    


    if((c2 > 1100) && speedup >= 0){
      if(left > right){
      leftpwm = speedup-left;
      rightpwm = speedup+leftpwm;

      analogWrite(11,rightpwm);
      analogWrite(9,leftpwm);

      Serial.print("\tLeft PWM ");Serial.print(leftpwm);
      Serial.print("\tRight PWM ");Serial.print(rightpwm);
      }
      else if(right > left){
      
      rightpwm = speedup-right;
      leftpwm = speedup+rightpwm;

      analogWrite(11,rightpwm);
      analogWrite(9,leftpwm);

      Serial.print("\tLeft PWM ");Serial.print(leftpwm);
      Serial.print("\tRight PWM ");Serial.print(rightpwm);
      }
      else{
      analogWrite(11,speedup);
      analogWrite(9,speedup);
      Serial.print("\tLeft PWM ");Serial.print(leftpwm);
      Serial.print("\tRight PWM ");Serial.print(rightpwm);
      }

      // Serial.print("\nLeft"); Serial.print(left_1);
      // Serial.print("\tRight"); Serial.print(right_1);

    }
    else if(c2 < 1070 && speeddown >= 0){
      analogWrite(10,speeddown);
      analogWrite(6,speeddown);
    }


    else{
      analogWrite(11,0);
      analogWrite(9,0);
      analogWrite(10,0);
      analogWrite(6,0);
    }
    // analogWrite(11,0);
    // analogWrite(9,0);

    // Debug print
     //Serial.print("\nSpeedup"); Serial.print(speedup);
    // Serial.print("\nSpeed "); Serial.print(speed);

    // Serial.print("\nc1: "); Serial.print(c1);
    // Serial.print("\nc2: "); Serial.print(c2);
    // Serial.print("\tc3: "); Serial.print(c3);
    Serial.println();

  }
}














// Interrupt to read PPM pulses
void ppmISR() {
  unsigned long time = micros();
  unsigned long pulseWidth = time - lastTime;
  lastTime = time;

  if (pulseWidth > 3000) { // sync pulse
    channelIndex = 0;
  } else {
    if (channelIndex < numChannels) {
      channels[channelIndex] = pulseWidth; // store channel value
      channelIndex++;
    }
  }
}
