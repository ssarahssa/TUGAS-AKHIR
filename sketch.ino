#define BLYNK_TEMPLATE_ID "TMPL6kH3ldkz1"
#define BLYNK_TEMPLATE_NAME "RUANGAN UJIAN"
#define BLYNK_AUTH_TOKEN "xR5Sf2CvzE_wLhunASsxQ9EF-vghBbJ7"


#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
#include <DHT.h>
#include <LiquidCrystal_I2C.h>


char ssid[] = "Wokwi-GUEST";
char pass[] = "";


#define DHTTYPE DHT22


#define DHTPIN1 15
#define DHTPIN2 4
#define DHTPIN3 16


#define FAN1 25
#define FAN2 26
#define FAN3 27


DHT dht1(DHTPIN1, DHTTYPE);
DHT dht2(DHTPIN2, DHTTYPE);
DHT dht3(DHTPIN3, DHTTYPE);


LiquidCrystal_I2C lcd(0x27, 20, 4);


BlynkTimer timer;


bool notif1 = false;
bool notif2 = false;
bool notif3 = false;


void sendData() {


  float h1 = dht1.readHumidity();
  float t1 = dht1.readTemperature();


  float h2 = dht2.readHumidity();
  float t2 = dht2.readTemperature();


  float h3 = dht3.readHumidity();
  float t3 = dht3.readTemperature();


  if (isnan(h1) || isnan(h2) || isnan(h3)) {
    return;
  }


  bool fan1 = t1 > 18;
  bool fan2 = t2 > 18;
  bool fan3 = t3 > 18;


  digitalWrite(FAN1, fan1);
  digitalWrite(FAN2, fan2);
  digitalWrite(FAN3, fan3);


  Blynk.virtualWrite(V0, h1);
  Blynk.virtualWrite(V1, h2);
  Blynk.virtualWrite(V2, h3);


  Blynk.virtualWrite(V3, t1);
  Blynk.virtualWrite(V4, t2);
  Blynk.virtualWrite(V5, t3);


  Blynk.virtualWrite(V6, fan1);
  Blynk.virtualWrite(V7, fan2);
  Blynk.virtualWrite(V8, fan3);


  lcd.clear();


  lcd.setCursor(0, 0);
  lcd.print("R1:");
  lcd.print(t1,1);
  lcd.print((char)223);
  lcd.print("C ");
  lcd.print(fan1 ? "ON" : "OFF");


  lcd.setCursor(0, 1);
  lcd.print("R2:");
  lcd.print(t2,1);
  lcd.print((char)223);
  lcd.print("C ");
  lcd.print(fan2 ? "ON" : "OFF");


  lcd.setCursor(0, 2);
  lcd.print("R3:");
  lcd.print(t3,1);
  lcd.print((char)223);
  lcd.print("C ");
  lcd.print(fan3 ? "ON" : "OFF");


  lcd.setCursor(0, 3);
  lcd.print("SUHU RUANGAN UJIAN");


if (t1 < 18 && !notif1) {
  Blynk.logEvent("suhu_rendah", "Suhu ruang 1 sudah di bawah 18°C");
  notif1 = true;
}


if (t2 < 18 && !notif2) {
  Blynk.logEvent("suhu_rendah", "Suhu ruang 2 sudah di bawah 18°C");
  notif2 = true;
}


if (t3 < 18 && !notif3) {
  Blynk.logEvent("suhu_rendah", "Suhu ruang 3 sudah di bawah 18°C");
  notif3 = true;
}


if (t1 > 18) notif1 = false;
if (t2 > 18) notif2 = false;
if (t3 > 18) notif3 = false;


  Serial.println("===== SUHU RUANGAN UJIAN =====");
  Serial.printf("Ruang1 : %.1f%% | %.1fC\n", h1, t1);
  Serial.printf("Ruang2 : %.1f%% | %.1fC\n", h2, t2);
  Serial.printf("Ruang3 : %.1f%% | %.1fC\n", h3, t3);
}


void setup() {


  Serial.begin(115200);


  pinMode(FAN1, OUTPUT);
  pinMode(FAN2, OUTPUT);
  pinMode(FAN3, OUTPUT);


  dht1.begin();
  dht2.begin();
  dht3.begin();


  lcd.init();
  lcd.backlight();


  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);


  timer.setInterval(2000L, sendData);
}


void loop() {
  Blynk.run();
  timer.run();
}
