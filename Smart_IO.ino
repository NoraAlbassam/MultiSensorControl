#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT11.h>
#include <Servo.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

#define DHT11_PIN 2
DHT11 DHT(DHT11_PIN);

#define trigPin 9
#define echoPin 10

#define ldrPin A0
#define led 4

#define potPin A5
#define servoPin 3
Servo myServo;

#define btn 8
#define ledGrn 7
#define ledRd 6
int state = 0;
bool lastBtn = LOW;

String mode = "off";

void setup() {
  Serial.begin(9600);
  Serial.println("choose: lcd / servo / ldr / rgb / off");

  lcd.init(); lcd.backlight();
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(led, OUTPUT);
  pinMode(btn, INPUT);
  pinMode(ledGrn, OUTPUT);
  pinMode(ledRd, OUTPUT);
  myServo.attach(servoPin);
}

void loop() {
  if (Serial.available()) {
    mode = Serial.readStringUntil('\n');
    mode.trim();
    Serial.print("current mode: ");
    Serial.println(mode);
  }

  if (mode == "servo") {
    int potValue = analogRead(potPin);
    int angle = map(potValue, 0, 1023, 0, 180);
    myServo.write(angle);
    Serial.print("servo angle: ");
    Serial.println(angle);
    delay(100);
  }

  else if (mode == "lcd") {
    double temp = DHT.readTemperature();
    double humi = DHT.readHumidity();

    digitalWrite(trigPin, LOW); delayMicroseconds(2);
    digitalWrite(trigPin, HIGH); delayMicroseconds(10);
    digitalWrite(trigPin, LOW);
    double duration = pulseIn(echoPin, HIGH);
    double distance = duration * 0.0343 / 2;

    lcd.setCursor(0, 0);
    lcd.print("T:"); lcd.print(temp, 1);
    lcd.print(" H:"); lcd.print(humi, 0); lcd.print("%   ");
    lcd.setCursor(0, 1);
    lcd.print("D:"); lcd.print(distance, 1); lcd.print("cm    ");

    Serial.print("T: "); Serial.print(temp);
    Serial.print(" H: "); Serial.print(humi);
    Serial.print(" D: "); Serial.println(distance);

    delay(1000);
  }

  else if (mode == "ldr") {
    int ldrValue = analogRead(ldrPin);
    Serial.print("ldr: ");
    Serial.println(ldrValue);
    digitalWrite(led, ldrValue < 50 ? HIGH : LOW);
    delay(200);
  }

  else if (mode == "rgb") {
    bool btnState = digitalRead(btn);
    if (btnState == HIGH && lastBtn == LOW) {
      state++;
      if (state > 2) state = 0;

      if (state == 0) {
        digitalWrite(ledGrn, LOW);
        digitalWrite(ledRd, LOW);
      } else if (state == 1) {
        digitalWrite(ledGrn, HIGH);
        digitalWrite(ledRd, LOW);
      } else if (state == 2) {
        digitalWrite(ledGrn, LOW);
        digitalWrite(ledRd, HIGH);
      }
      Serial.print("rgb state: ");
      Serial.println(state);
    }
    lastBtn = btnState;
    delay(100);
  }

  else if (mode == "off") {
    digitalWrite(led, LOW);
    digitalWrite(ledGrn, LOW);
    digitalWrite(ledRd, LOW);
    // myServo.write(90);
  }

  else if (mode != "") {
    Serial.println("invalid! please try again: lcd / servo / ldr / rgb / off");
    mode = "off";
  }
}

