#define BLYNK_PRINT Serial
#define BLYNK_TEMPLATE_ID "TMPL3Hww0z7O7"
#define BLYNK_TEMPLATE_NAME "Coal Mining Project"
#define BLYNK_AUTH_TOKEN "WUSPhVdJGhxTNtoHbG6utwcmQWSVUYsn"

#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#include <DHT.h>
#include <LiquidCrystal_I2C.h>
#include <TinyGPSPlus.h>
#include <SoftwareSerial.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

TinyGPSPlus gps;

SoftwareSerial sgsm(D7, D6);

float gpslat = 10.8057844;
float gpslon = 78.6703556;


#define b1 D3
#define DHTPIN D4
#define buzzer D5
#define DHTTYPE DHT11
#define mq6_sensor A0

DHT dht(DHTPIN, DHTTYPE);

char ssid[] = "coalmine";
char pass[] = "1122334455";

void send_location_sms() {
  sgsm.listen();
  sgsm.println("AT+CMGF=1");
  delay(1000);

  sgsm.println("AT+CMGS=\"+919342339118\"");
  delay(1000);

  sgsm.print("Employee Location:\n");
  sgsm.print("https://maps.google.com/?q=");
  sgsm.print(String(gpslat, 6));
  sgsm.print(",");
  sgsm.print(String(gpslon, 6));

  delay(500);
  sgsm.write(26);   
  delay(3000);
}

void send_temp_sms() {
  sgsm.listen();
  sgsm.println("AT+CMGF=1");
  delay(1000);

  sgsm.println("AT+CMGS=\"+919342339118\"");
  delay(1000);

  sgsm.print("ALERT! Temperature is too HIGH");
  delay(500);
  sgsm.write(26);
  delay(3000);
}

void send_gas_sms() {
  sgsm.listen();
  sgsm.println("AT+CMGF=1");
  delay(1000);

  sgsm.println("AT+CMGS=\"+919342339118\"");
  delay(1000);

  sgsm.print("ALERT! Gas level is too HIGH");
  delay(500);
  sgsm.write(26);
  delay(3000);
}

// ---------------- SETUP ----------------
void setup() {
  pinMode(b1, INPUT);
  pinMode(buzzer, OUTPUT);

  Serial.begin(9600);
  sgsm.begin(9600);

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0,0);
  lcd.print("Coal Mining");
  lcd.setCursor(0,1);
  lcd.print("Safety System");
  delay(2000);
  lcd.clear();

  dht.begin();

  lcd.print("Connecting WiFi");
  WiFi.begin(ssid, pass);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
  }
  lcd.clear();
  lcd.print("WiFi Connected");
  delay(1500);
  lcd.clear();

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
}

void loop() {
  Blynk.run();

  float h = dht.readHumidity();
  float t = dht.readTemperature();
  float f = dht.readTemperature(true);
  int gas_val = analogRead(mq6_sensor);

  Serial.print("Temp F: ");
  Serial.print(f);
  Serial.print("  Gas: ");
  Serial.println(gas_val);

  // -------- LCD --------
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Temp(F): ");
  lcd.print(f);
  lcd.setCursor(0,1);
  lcd.print("Gas value: ");
  lcd.print(gas_val);
  delay(3000);

  // -------- Blynk --------
  Blynk.virtualWrite(V0, f);
  Blynk.virtualWrite(V1, h);
  Blynk.virtualWrite(V4, gas_val);

  // -------- TEMP ALERT --------
  if (f >= 90) {
    digitalWrite(buzzer, HIGH);
    send_temp_sms();
    delay(500);
    send_location_sms();
    delay(5000);
  } else {
    digitalWrite(buzzer, LOW);
  }

  // -------- GAS ALERT --------
  if (gas_val > 350) {
    digitalWrite(buzzer, HIGH);
    send_gas_sms();
    delay(500);
    send_location_sms();
    delay(5000);
  } else {
    digitalWrite(buzzer, LOW);
  }

  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Lattitude:");
  lcd.print(gpslat,4);
  lcd.setCursor(0,1);
  lcd.print("Longitude:");
  lcd.print(gpslon,4);
  delay(3000);
}
