// #include <Arduino.h> // remove if using Arduino IDE
#include <Servo.h>

Servo myservo;

int car_speed = 128;  // do not increase, otherwise the car may not work properly

int servoPin = 10; // Servo connected to digital pin 10

int trig = 12;    // ultrasonic trig pin
int echoPin = 13;  // ultrasonic echo pin

int range = 30;  // distance threshold in cm

// motor pins
// use PWM pins except pin 9 and 10 because they are used by the servo
int motor1_pin1 = 5;
int motor1_pin2 = 6;
int motor2_pin1 = 3;
int motor2_pin2 = 11;

int obstacle_angle = 90;
int state = 0; 

// Function declarations
// you can remove if using Arduino IDE
// void forward();
// void backward();
// void turnRight();
// void turnLeft();
// void stopMotor();
// float distance();
// void scanObstacle();
// void approachObstacle();
// void trackObstacle();

// -------------------
void setup() {
  pinMode(trig, OUTPUT);
  pinMode(echoPin, INPUT);

  pinMode(motor1_pin1, OUTPUT);
  pinMode(motor1_pin2, OUTPUT);
  pinMode(motor2_pin1, OUTPUT);
  pinMode(motor2_pin2, OUTPUT);

  Serial.begin(9600);

  myservo.attach(servoPin);
  myservo.write(90);
}

// -------------------
void loop() {
  if(state == 0) scanObstacle();
  else if(state == 1) approachObstacle();
  else if(state == 2) trackObstacle();
}

// -------------------
// you can change servo scanning pattern here
void scanObstacle() {
  for(int angle = 90; angle <= 150; angle += 5) {
    myservo.write(angle);
    delay(50);

    if(distance() <= range) {
      obstacle_angle = angle;
      state = 1;
      return;
    }
  }

  for(int angle = 150; angle >= 30; angle -= 5) {
    myservo.write(angle);
    delay(50);

    if(distance() <= range) {
      obstacle_angle = angle;
      state = 1;
      return;
    }
  }

  for(int angle = 30; angle <= 90; angle += 5) {
    myservo.write(angle);
    delay(50);

    if(distance() <= range) {
      obstacle_angle = angle;
      state = 1;
      return;
    }
  }
}

// -------------------
// Function to approach the detected obstacle
void approachObstacle() {
  unsigned long startTime = millis(); 

  myservo.write(90);
  delay(100);

  while (true) {
    float d = distance();

    if (millis() - startTime > 3000) {
      stopMotor();
      state = 0;
      return;
    }

    if (d <= range) {
      stopMotor();
      break;
    }

    if (obstacle_angle < 90) {
      turnRight();
      Serial.println("Action: TURN RIGHT");
    }
    else if (obstacle_angle > 90) {
      turnLeft();
      Serial.println("Action: TURN LEFT");
    }
    else {
      stopMotor();
      Serial.println("Action: STOP");
    }

    delay(50);
  }

  if (distance() <= range) {
    while (true) {
      float d = distance();


      if (d > range) {
        stopMotor();
        state = 0;  
        return;
      }

  
      if (d <= 10) {
        stopMotor();
        state = 2;  
        return;
      }

      forward();
      delay(50);
    }
  }


  else {
    stopMotor();
    state = 0;
  }

}

// -------------------
// Function to track the detected obstacle
void trackObstacle() {
  float d = distance();

  if (d > range) {
    stopMotor();
    state = 0; 
    return;
  }

  if (d < 10) {
      backward();
  }

  else if (d > 15) {
      forward();
  }
  else {
    stopMotor();
  }
}

// -------------------
// Functions to run the motors
void stopMotor() {
  analogWrite(motor1_pin1, LOW);
  analogWrite(motor1_pin2, LOW);
  analogWrite(motor2_pin1, LOW);
  analogWrite(motor2_pin2, LOW);
}

void forward() {
  analogWrite(motor1_pin1, car_speed);
  analogWrite(motor1_pin2, LOW);
  analogWrite(motor2_pin1, car_speed);
  analogWrite(motor2_pin2, LOW);
}

void backward() {
  analogWrite(motor1_pin1, LOW);
  analogWrite(motor1_pin2, car_speed);
  analogWrite(motor2_pin1, LOW);
  analogWrite(motor2_pin2, car_speed);
}

void turnRight() {
  analogWrite(motor1_pin1, car_speed);
  analogWrite(motor1_pin2, LOW);
  analogWrite(motor2_pin1, LOW);
  analogWrite(motor2_pin2, LOW);
}

void turnLeft() {
  analogWrite(motor1_pin1, LOW);
  analogWrite(motor1_pin2, LOW);
  analogWrite(motor2_pin1, car_speed);
  analogWrite(motor2_pin2, LOW);
}

// -------------------
// Function to measure distance using ultrasonic sensor
float distance() {
  long duration, dist;
  digitalWrite(trig, LOW);
  delayMicroseconds(2);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);

  duration = pulseIn(echoPin, HIGH);
  dist = (duration / 2) * 0.0343;
  return dist;
}
