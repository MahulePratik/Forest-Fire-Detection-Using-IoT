#include <LiquidCrystal.h>
#include <SoftwareSerial.h>

#define FLAME_SENSOR 2
#define SMOKE_SENSOR A0
#define TEMP_SENSOR A1
#define BUZZER 8
#define MOTOR 7

SoftwareSerial gsm(9, 10); // RX, TX
LiquidCrystal lcd(12, 11, 5, 4, 3, 6);

int smokeThreshold = 300;
float tempThreshold = 50.0;

void sendSMS(String message) {
  gsm.println("AT+CMGF=1");
  delay(1000);
  gsm.println("AT+CMGS=\"+91XXXXXXXXXX\""); // replace number
  delay(1000);
  gsm.print(message);
  delay(100);
  gsm.write(26);
  delay(3000);
}

void setup() {
  pinMode(FLAME_SENSOR, INPUT);
  pinMode(BUZZER, OUTPUT);
  pinMode(MOTOR, OUTPUT);

  lcd.begin(16, 2);
  lcd.print("Forest Fire");
  lcd.setCursor(0, 1);
  lcd.print("Detection Sys");

  gsm.begin(9600);
  delay(2000);

  digitalWrite(BUZZER, LOW);
  digitalWrite(MOTOR, LOW);
}

void loop() {
  int flame = digitalRead(FLAME_SENSOR);
  int smoke = analogRead(SMOKE_SENSOR);
  int tempValue = analogRead(TEMP_SENSOR);
  float temperature = tempValue * (5.0 / 1023.0) * 100;

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Temp:");
  lcd.print(temperature);
  lcd.print("C");

  lcd.setCursor(0, 1);
  lcd.print("Smoke:");
  lcd.print(smoke);

  if (flame == LOW || smoke > smokeThreshold || temperature > tempThreshold) {
    digitalWrite(BUZZER, HIGH);
    digitalWrite(MOTOR, HIGH);

    lcd.clear();
    lcd.print("FIRE ALERT!");

    sendSMS("ALERT! Forest Fire Detected. Immediate action required.");
    delay(5000);
  } else {
    digitalWrite(BUZZER, LOW);
    digitalWrite(MOTOR, LOW);
  }

  delay(2000);
}
