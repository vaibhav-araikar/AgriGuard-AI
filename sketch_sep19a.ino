#include <LiquidCrystal.h>

// Pin Connections 
const int rs = 7, en = 6, d4 = 5, d5 = 4, d6 = 3, d7 = 2;
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

const int redLedPin = 8;
const int yellowLedPin = 9;
const int greenLedPin = 10;
const int buzzerPin = 11;
const int relayPin = 12;
const int optocouplerPin = 13;
const int tamperPin = A1; // A1 pin ko tamper switch ke liye use karte hain
const int currentPin = A0; // Potentiometer

void setup() {
  // Sabhi output pins ko set karein
  pinMode(redLedPin, OUTPUT);
  pinMode(yellowLedPin, OUTPUT);
  pinMode(greenLedPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);
  pinMode(relayPin, OUTPUT);

  // all input pins set
  pinMode(optocouplerPin, INPUT);
  pinMode(tamperPin, INPUT_PULLUP); // Tamper switch ke liye internal pull-up use karein

  // LCD start
  lcd.begin(16, 2);
  lcd.print("System Starting");
  digitalWrite(yellowLedPin, HIGH); // Yellow LED on karein jab system start ho
  delay(2000);
  digitalWrite(yellowLedPin, LOW);
}

void loop() {
  // Sensor values read karein
  int currentReading = analogRead(currentPin);
  bool voltageStatus = digitalRead(optocouplerPin);
  bool tamperStatus = digitalRead(tamperPin);

  // Check karein ki tamper hua hai ya nahi
  if (tamperStatus == LOW) { // Agar tamper switch release hua (box khula)
    lcd.clear();
    lcd.print("ALERT!");
    lcd.setCursor(0, 1);
    lcd.print("Tampering Detect");
    
    digitalWrite(redLedPin, HIGH);
    digitalWrite(greenLedPin, LOW);
    digitalWrite(buzzerPin, HIGH);
    digitalWrite(relayPin, HIGH); // Relay ON
    delay(5000); // 5 second ke liye alarm
    digitalWrite(buzzerPin, LOW);
    digitalWrite(relayPin, LOW);
  } 
  // Check karein ki fence voltage theek hai ya nahi
  else if (voltageStatus == LOW) { // Agar optocoupler se signal nahi aa raha (taar toota)
    lcd.clear();
    lcd.print("FENCE FAULT!");
    lcd.setCursor(0, 1);
    lcd.print("Wire Cut/No Volt");

    digitalWrite(redLedPin, HIGH);
    digitalWrite(greenLedPin, LOW);
    digitalWrite(buzzerPin, HIGH);
    delay(1000);
    digitalWrite(buzzerPin, LOW);
  }
  // Sab kuch theek hai
  else {
    lcd.clear();
    lcd.print("System Secure");
    lcd.setCursor(0, 1);
    lcd.print("Fence Voltage: OK");

    digitalWrite(greenLedPin, HIGH);
    digitalWrite(redLedPin, LOW);
    digitalWrite(buzzerPin, LOW);
    digitalWrite(relayPin, LOW);
  }

  delay(500); // Har aadhe second mein check karein
}