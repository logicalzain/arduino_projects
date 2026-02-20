// #include<Arduino.h>
#include<LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

float distance= 14.00 ; // distance between two sensors in cm
float time1, time2;

void calculate_speed();

void setup() {
  Serial.begin(9600); 
  pinMode(11, INPUT); // senor 1
  pinMode(13, INPUT); // sensor 2
  pinMode(9, OUTPUT); // Buzzer pin

// Initial LCD display
//====================================
  lcd.init();
  lcd.backlight();
  delay(1000);
  lcd.setCursor(0,0);
  lcd.print("Project: ");
  lcd.setCursor(0,1);
  lcd.print(" Speed Detector");
  delay(2000);
  lcd.clear();
  delay(500);
//====================================

}

bool started = false; // has the vehicle started passing through the sensors?
int direction; // direction of the vehicle (1 for sensor 1 to sensor 2, 2 for sensor 2 to sensor 1)
bool waiting = false; // are we waiting for a vehicle to start passing through the sensors?

void loop() {

// If we haven't started and we're not waiting, show the waiting message
//====================================  
  if(!started && !waiting){
    lcd.setCursor(0,0);
    lcd.print(" Waiting for ");
    lcd.setCursor(0,1);
    lcd.print(" vehicle...  ");
    waiting = true;
  }
//====================================

// Check if a vehicle has started passing through the sensors
//====================================
  if(!started){
    if (digitalRead(11) == LOW) {
      time1 = millis();
     started = true;
     direction = 1;
    }

    else if ( digitalRead(13) == LOW) {
      time1 = millis();
      started = true;
      direction = 2;
    }
  }
  //====================================

// If we've started
//====================================
  if(started){
    float x = millis();
    float elapsed = x - time1;

    // Check if the vehicle has passed through the second sensor
    // =====================================
    if((direction == 1 && digitalRead(13) == LOW) || 
       (direction == 2 && digitalRead(11) == LOW)){
      calculate_speed();
      started = false;
      waiting = false;
    }
    // =====================================

    // Check for timeout (if the vehicle takes too long to pass through the second sensor)
    // =====================================
    else if(elapsed > 3000){ // timeout after 3 seconds
      started = false;
      waiting = false;
      lcd.clear();
      lcd.setCursor(0,0);
      lcd.print(" Timeout!    ");
      lcd.setCursor(0,1);
      lcd.print(" Too slow/stopped");
      delay(2000);
      lcd.clear();
      // =====================================
   }
  }
}

// Function to calculate speed and display results
void calculate_speed(){
  time2 = millis();
  float time_taken = (time2 - time1)/1000; // time in seconds
  float speed = distance / time_taken; // speed in cm/s
  speed = speed * 0.036; // speed in km/h
  lcd.setCursor(0,0);
  lcd.print(" Speed:       ");
  lcd.setCursor(7,0);
  lcd.print(speed);
  lcd.setCursor(13,0);
  lcd.print("km/h");
int beepDelay;

// If speed is over 5 km/h,
if (speed > 5){
  lcd.setCursor(0,1);
  lcd.print("Over Speeding!");

  beepDelay = 200;   // fast beep
}
else{
  lcd.setCursor(0,1);
  lcd.print("  Safe Speed  ");

  beepDelay = 1000;   // slow beep
}

//  Beep continuously for total 2000 ms
unsigned long startTime = millis();

while (millis() - startTime < 2000) {

  digitalWrite(9, HIGH);
  delay(beepDelay / 2);

  digitalWrite(9, LOW);
  delay(beepDelay / 2);
}

  lcd.clear();
}