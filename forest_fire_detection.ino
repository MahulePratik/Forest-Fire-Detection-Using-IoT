#include <LiquidCrystal.h>
#include <SoftwareSerial.h>

/* LCD Pins */
LiquidCrystal lcd(12,11,5,6,7,8);

/* GSM Module */
SoftwareSerial gsm(9,10); // RX, TX

/* Sensor Pins */
#define FLAME_SENSOR 2
#define SMOKE_SENSOR A0
#define TEMP_SENSOR  A1

/* Output Devices */
#define BUZZER 3
#define MOTOR  4

/* Threshold Values */
int smokeThreshold = 300;
int tempThreshold  = 50;   // 50°C

void setup()
{
  pinMode(FLAME_SENSOR, INPUT);
  pinMode(BUZZER, OUTPUT);
  pinMode(MOTOR, OUTPUT);

  digitalWrite(BUZZER, LOW);
  digitalWrite(MOTOR, LOW);

  lcd.begin(16,2);
  lcd.print("Forest Fire");
  lcd.setCursor(0,1);
  lcd.print("Detection Sys");

  gsm.begin(9600);
  Serial.begin(9600);

  delay(2000);
  lcd.clear();
}

void loop()
{
  int flame = digitalRead(FLAME_SENSOR);
  int smoke = analogRead(SMOKE_SENSOR);
  int tempValue = analogRead(TEMP_SENSOR);

  float temperature = (tempValue * 5.0 * 100.0) / 1024;

  lcd.setCursor(0,0);
  lcd.print("T:");
  lcd.print(temperature);
  lcd.print("C ");

  lcd.setCursor(0,1);
  lcd.print("S:");
  lcd.print(smoke);

  if(flame == LOW || smoke > smokeThreshold || temperature > tempThreshold)
  {
    digitalWrite(BUZZER, HIGH);
    digitalWrite(MOTOR, HIGH);

    lcd.clear();
    lcd.print("FIRE DETECTED");

    sendSMS();
    delay(5000);
  }
  else
  {
    digitalWrite(BUZZER, LOW);
    digitalWrite(MOTOR, LOW);
  }

  delay(1000);
}

/* Function to Send SMS */
void sendSMS()
{
  gsm.println("AT");
  delay(1000);
  gsm.println("AT+CMGF=1");
  delay(1000);
  gsm.println("AT+CMGS=\"+91XXXXXXXXXX\"");   // Replace with phone number
  delay(1000);
  gsm.println("ALERT! Forest Fire Detected. Take Immediate Action.");
  delay(1000);
  gsm.write(26);   // CTRL+Z
  delay(3000);
}
