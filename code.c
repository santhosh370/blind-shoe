#include <LiquidCrystal.h>

// LCD pins (RS, EN, D4, D5, D6, D7)
LiquidCrystal lcd(7, 6, 5, 4, 3, 2);

// Ultrasonic pins
#define trigPin 9
#define echoPin 8

// Output devices
#define buzzer 10
#define vibration 11

long duration;
int distance;

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(buzzer, OUTPUT);
  pinMode(vibration, OUTPUT);

  lcd.begin(16, 2);
  lcd.print("Blind Show");
  lcd.setCursor(0,1);
  lcd.print("System Ready");

  delay(2000);
  lcd.clear();
}

void loop() {

  // Ultrasonic trigger
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH);
  distance = duration * 0.034 / 2;

  lcd.setCursor(0,0);
  lcd.print("Distance: ");
  lcd.print(distance);
  lcd.print("cm   ");

  if (distance > 0 && distance < 50) {
    digitalWrite(buzzer, HIGH);
    digitalWrite(vibration, HIGH);

    lcd.setCursor(0,1);
    lcd.print("Obstacle Ahead ");
  } 
  else {
    digitalWrite(buzzer, LOW);
    digitalWrite(vibration, LOW);

    lcd.setCursor(0,1);
    lcd.print("Path is Clear  ");
  }

  delay(300);
}