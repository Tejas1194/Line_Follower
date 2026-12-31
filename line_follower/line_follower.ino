#include<NewPing.h>
#include<Servo.h>

// Define pins for Ultrasonic Sensor
int trigpin=A1;
int echopin=A2;
#define maximum_distance 200
int distance;
NewPing sonar(trigpin,echopin,maximum_distance);

// Define Servo
Servo servo_motor;

// Define pins for L298 (Drive Motors)
int mot1=3;  // Left motor pair
int mot2=11; // Left motor pair
int mot3=10; // Right motor pair
int mot4=8;  // Right motor pair

// Define pins for L293D (Pulley Motor)
int mot5=5;
int mot6=6;

// Define pins for IR Sensors
int left=13;
int right=4;
int Left=0;
int Right=0;

void setup()
{
  pinMode(mot1,OUTPUT);
  pinMode(mot2,OUTPUT);
  pinMode(mot3,OUTPUT);
  pinMode(mot4,OUTPUT);
  pinMode(mot5,OUTPUT);
  pinMode(mot6,OUTPUT);
  pinMode(left,INPUT);
  pinMode(right,INPUT);

  servo_motor.attach(7);
  servo_motor.write(100); // Set servo to initial position
  delay(500);

  Serial.begin(9600);

  digitalWrite(left,HIGH);
  digitalWrite(right,HIGH);
}

// Function to read from ultrasonic sensor
int readPing(){
  delay(70);
  int cm=sonar.ping_cm();
  if(cm==0){
    cm=250; // If out of range, set to max
  }
  return cm;
}

// Function to lower the pulley
void pulleydown() {
  analogWrite(mot5,0);
  analogWrite(mot6,100); // Run pulley motor down
  delay(400);
  analogWrite(mot5,0);
  analogWrite(mot6,0); // Stop pulley motor
  delay (2000); // Wait for electromagnet
}

// Function to raise the pulley
void pulleyup(){
  analogWrite(mot5,100); // Run pulley motor up
  analogWrite(mot6,0);
  delay(400);
  analogWrite(mot5,0);
  analogWrite(mot6,0); // Stop pulley motor
  delay (2000);
}

// Line-following correction: Turn LEFT
void LEFT (void)
{
  while(Left==0)
  {
    Left=digitalRead(left);
    Right=digitalRead(right);
    if(Right==0) // Check for sharp corner
    {
      int lprev=Left;
      int rprev=Right;
      STOP();
      while(((lprev==Left)&&(rprev==Right))==1)
      {
        Left=digitalRead(left);
        Right=digitalRead(right);
      }
    }
    // Motor logic for turning left
    analogWrite(mot2, 255);
    analogWrite(mot1, 0);
    analogWrite(mot4, 0);
    analogWrite(mot3, 255);
  }
  // Resume forward motion
  analogWrite(mot2, 255);
  analogWrite(mot1, 0);
  analogWrite(mot4, 255);
  analogWrite(mot3, 0);
}

// Line-following correction: Turn RIGHT
void RIGHT (void)
{
  while(Right==0)
  {
    Left=digitalRead(left);
    Right=digitalRead(right);
    if(Left==0) // Check for sharp corner
    {
      int lprev=Left;
      int rprev=Right;
      STOP();
      while(((lprev==Left)&&(rprev==Right))==1)
      {
        Left=digitalRead(left);
        Right=digitalRead(right);
      }
    }
    // Motor logic for turning right
    analogWrite(mot2, 0);
    analogWrite(mot1, 255);
    analogWrite(mot4, 255);
    analogWrite(mot3, 0);
  }
  // Resume forward motion
  analogWrite(mot2, 255);
  analogWrite(mot1, 0);
  analogWrite(mot4, 255);
  analogWrite(mot3, 0);
}

// Stop all drive motors
void STOP (void)
{
  analogWrite(mot1, 0);
  analogWrite(mot2, 0);
  analogWrite(mot3, 0);
  analogWrite(mot4,0);
}

// Main autonomous loop
void loop()
{
  // 1. check for obstacles
  distance=readPing();
  Serial.print(distance);

  if (distance <= 15) {
    // 2. OBSTACLE DETECTED: START MANAGEMENT SEQUENCE

    STOP(); // Stop all motors
    delay(1000);

    // Deploy arm
    for (int i=100;i<=180;i=i+1){
      servo_motor.write(i);
      delay(100);
    }

    pulleydown(); // Lower electromagnet
    delay(1000);

    // Retract arm to drop obstacle
    for (int j=100;j<=180;j=j+4){
      servo_motor.write(280-j);
      delay(100);
    }

    delay(1000);
    pulleyup(); // Raise electromagnet
    delay(1000);

  }
  else {
    // 3. NO OBSTACLE:  LINE FOLLOWING

    // Read sensor values
    Left = digitalRead(left);
    Right = digitalRead(right);

    // Implement line-following logic
    if (Left == 0 && Right == 1) {
      // Left sensor on line, turn left
      // (Original LEFT() logic was spin-left: L-Fwd, R-Rev)
      analogWrite(mot2, 255);
      analogWrite(mot1, 0);
      analogWrite(mot4, 0);
      analogWrite(mot3, 255);
    }
    else if (Left == 1 && Right == 0) {
      // Right sensor on line, turn right
      // (Original RIGHT() logic was spin-right: L-Rev, R-Fwd)
      analogWrite(mot2, 0);
      analogWrite(mot1, 255);
      analogWrite(mot4, 255);
      analogWrite(mot3, 0);
    }
    else {
      // Both sensors off line (or both on), move forward
      analogWrite(mot2, 255);
      analogWrite(mot1, 0);
      analogWrite(mot4, 255);
      analogWrite(mot3, 0);
    }
  }
  // The loop immediately repeats, checking for obstacles again.
}
