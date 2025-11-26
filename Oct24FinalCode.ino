#include <Ps3Controller.h>
#include <ESP32Servo.h>

// Motor pins (connect your motor driver)
const int motor1Pin1 = 16;  // Motor 1 forward
const int motor1Pin2 = 17;  // Motor 1 backward
const int motor2Pin1 = 18;  // Motor 2 forward
const int motor2Pin2 = 19;  // Motor 2 backward
const int motor3Pin1 = 27;  // Motor 3 forward
const int motor3Pin2 = 26;  // Motor 3 backward
const int motor4Pin1 = 25;  // Motor 4 forward
const int motor4Pin2 = 33;  // Motor 4 backward

// Motor speed (adjust as needed)
const int speed = 255;  // Max speed (0-255)

// Create servo objects

Servo srvMtr3; // Servo 3
Servo srvMtr4; // Gripper Servo 1
Servo srvMtr5; // Gripper Servo 2

// Controller Joystick Values
int   rightX, 

// Servo Positions

int servoPos3 = 90; // Initial position for Servo 3
int servoPos5 = 90;
int servoPos4 = 91;
bool gripperSwitch = false;


// Servo Pins
#
#define SERVO_PIN_3 23
#define SERVO_PIN_4 22 // Push Servo
#define SERVO_PIN_5 21 // Gripper Servo 

// Callback Function
void notify() {
    // Get Joystick values
    
    
    rightX = Ps3.data.analog.stick.rx;

    

    // Control Servo 3 with right joystick X-axis
    if (rightX < -10 && servoPos3 < 180) {
        servoPos3++;
        srvMtr3.write(servoPos3);
        delay(10);
    }
    if (rightX > 10 && servoPos3 > 0) {
        servoPos3--;
        srvMtr3.write(servoPos3);
        delay(10);
    }

    // Gripper Control
    if (Ps3.event.button_down.r2) {
        gripperSwitch = !gripperSwitch;  // Toggle gripper 1
        srvMtr5.write(gripperSwitch ? 120 : 90);
       delay(200); // Delay to prevent rapid toggling
    }

    if (Ps3.event.button_down.l2) {
          if (servoPos4 < 90){
          servoPos4 = servoPos4 + 2;
            srvMtr4.write(servoPos4);
          } 
    }

    if (Ps3.event.button_down.l1) {
          if (servoPos4 > 90){
          servoPos4 = servoPos4 - 2;
            srvMtr4.write(servoPos4);
          } 
    }
}

// On Connection function
void onConnect() {
    Serial.println("Connected.");
}

void setup() {
  Serial.begin(115200);
  Ps3.attach(notify);
  Ps3.attachOnConnect(onConnect);
  Ps3.begin();

  // Attach Servos to their respective pins
    
    srvMtr3.attach(SERVO_PIN_3);
    srvMtr4.attach(SERVO_PIN_4);
    srvMtr5.attach(SERVO_PIN_5);

    // Initialize servos
    
    srvMtr3.write(servoPos3);
    srvMtr4.write(servoPos4); // Set initial position for gripper 1
    srvMtr5.write(servoPos5); // Set initial position for gripper 2

    Serial.println("Ready.");

  // Set up motor pins as output
  pinMode(motor1Pin1, OUTPUT);
  pinMode(motor1Pin2, OUTPUT);
  pinMode(motor2Pin1, OUTPUT);
  pinMode(motor2Pin2, OUTPUT);
  pinMode(motor3Pin1, OUTPUT);
  pinMode(motor3Pin2, OUTPUT);
  pinMode(motor4Pin1, OUTPUT);
  pinMode(motor4Pin2, OUTPUT);

  // Initialize the PS3 controller
  if (Ps3.begin()) {
    Serial.println("PS3 controller connected!");
  } else {
    Serial.println("Error: PS3 controller not connected.");
  }
}

void loop() {
  // Check if PS3 controller is connected
  if (Ps3.isConnected()) {
    // D-Pad controls
    if (Ps3.data.button.up) {
      moveForward();  // D-Pad Up
    } else if (Ps3.data.button.down) {
      moveBackward(); // D-Pad Down
    } else if (Ps3.data.button.left) {
      moveLeft();     // D-Pad Left
    } else if (Ps3.data.button.right) {
      moveRight();    // D-Pad Right
    } 
    // Button controls for strafing and rotation
    else if (Ps3.data.button.triangle) {
      rotateClockwise();   // Triangle for clockwise rotation
    } else if (Ps3.data.button.circle) {
      rotateCounterclockwise();  // Circle for counterclockwise rotation
    } else if (Ps3.data.button.square) {
      strafeLeft();        // Square for strafe left
    } else if (Ps3.data.button.cross) {
      strafeRight();       // Cross for strafe right
    } else {
      stopMotors();  // Stop the motors if no button is pressed
    }
  }
}

// Function to stop all motors
void stopMotors() {
  analogWrite(motor1Pin1, 0);
  analogWrite(motor1Pin2, 0);
  analogWrite(motor2Pin1, 0);
  analogWrite(motor2Pin2, 0);
  analogWrite(motor3Pin1, 0);
  analogWrite(motor3Pin2, 0);
  analogWrite(motor4Pin1, 0);
  analogWrite(motor4Pin2, 0);
}

// Function to move forward
void moveForward() {
  analogWrite(motor1Pin1, speed);
  analogWrite(motor1Pin2, 0);
  analogWrite(motor2Pin1, speed);
  analogWrite(motor2Pin2, 0);
  analogWrite(motor3Pin1, speed);
  analogWrite(motor3Pin2, 0);
  analogWrite(motor4Pin1, speed);
  analogWrite(motor4Pin2, 0);
}

// Function to move backward
void moveBackward() {
  analogWrite(motor1Pin1, 0);
  analogWrite(motor1Pin2, speed);
  analogWrite(motor2Pin1, 0);
  analogWrite(motor2Pin2, speed);
  analogWrite(motor3Pin1, 0);
  analogWrite(motor3Pin2, speed);
  analogWrite(motor4Pin1, 0);
  analogWrite(motor4Pin2, speed);
}

// Function to strafe left
void strafeLeft() {
  analogWrite(motor1Pin1, 0);
  analogWrite(motor1Pin2, 0);
  analogWrite(motor2Pin1, 0);
  analogWrite(motor2Pin2, 0);
  analogWrite(motor3Pin1, 0);
  analogWrite(motor3Pin2, speed);
  analogWrite(motor4Pin1, 0);
  analogWrite(motor4Pin2, speed);
}

// Function to strafe right
void strafeRight() {
  analogWrite(motor1Pin1, 0);
  analogWrite(motor1Pin2, speed);
  analogWrite(motor2Pin1, 0);
  analogWrite(motor2Pin2, speed);
  analogWrite(motor3Pin1, 0);
  analogWrite(motor3Pin2, 0);
  analogWrite(motor4Pin1, 0);
  analogWrite(motor4Pin2, 0);
}

// Function to rotate clockwise
void rotateClockwise() {
  analogWrite(motor1Pin1, 0);
  analogWrite(motor1Pin2, 0);
  analogWrite(motor2Pin1, 0);
  analogWrite(motor2Pin2, 0);
  analogWrite(motor3Pin1, speed);
  analogWrite(motor3Pin2, 0);
  analogWrite(motor4Pin1, speed);
  analogWrite(motor4Pin2, 0);
}

// Function to rotate counterclockwise
void rotateCounterclockwise() {
  analogWrite(motor1Pin1, speed);
  analogWrite(motor1Pin2, 0);
  analogWrite(motor2Pin1, speed);
  analogWrite(motor2Pin2, 0);
  analogWrite(motor3Pin1, 0);
  analogWrite(motor3Pin2, 0);
  analogWrite(motor4Pin1, 0);
  analogWrite(motor4Pin2, 0);
}

// Function to move left
void moveLeft() {
  analogWrite(motor1Pin1, 0);
  analogWrite(motor1Pin2, speed);
  analogWrite(motor2Pin1, speed);
  analogWrite(motor2Pin2, 0);
  analogWrite(motor3Pin1, 0);
  analogWrite(motor3Pin2, speed);
  analogWrite(motor4Pin1, speed);
  analogWrite(motor4Pin2, 0);
}

// Function to move right
void moveRight() {
  analogWrite(motor1Pin1, speed);
  analogWrite(motor1Pin2, 0);
  analogWrite(motor2Pin1, 0);
  analogWrite(motor2Pin2, speed);
  analogWrite(motor3Pin1, speed);
  analogWrite(motor3Pin2, 0);
  analogWrite(motor4Pin1, 0);
  analogWrite(motor4Pin2, speed);
}
