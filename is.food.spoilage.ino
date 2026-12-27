#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

// ======= PINS =======
#define DHTPIN 2          // DHT11 data pin
#define DHTTYPE DHT11
#define MQ5_PIN A0        // Gas sensor analog pin
#define RED_LED 8
#define GREEN_LED 7
#define BUZZER 9

// ======= THRESHOLDS (Adjust after testing) =======
int gasThreshold = 600;      // Example: MQ-5 value above this = spoilage
float tempThreshold = 32.0;  // °C
float humThreshold = 65.0;   // %

DHT dht(DHTPIN, DHTTYPE);
LiquidCrystal_I2C lcd(0x27, 16, 2); // Change 0x27 → 0x3F if needed

void setup() {
  Serial.begin(9600);
  dht.begin();
  lcd.init();
  lcd.backlight();

  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  lcd.setCursor(0,0);
  lcd.print("Food Spoilage");
  lcd.setCursor(0,1);
  lcd.print("System Ready!");
  delay(2000);
  lcd.clear();
}

void loop() {
  // ===== READ SENSORS =====
  int gasValue = analogRead(MQ5_PIN);
  float temp = dht.readTemperature();
  float hum = dht.readHumidity();

  // Print readings to Serial Monitor for calibration
  Serial.print("Gas: "); Serial.print(gasValue);
  Serial.print("  Temp: "); Serial.print(temp);
  Serial.print("  Humidity: "); Serial.println(hum);

  // ===== SHOW ON LCD =====
  lcd.setCursor(0,0);
  lcd.print("G:");
  lcd.print(gasValue);
  lcd.print(" T:");
  lcd.print(temp);
  lcd.print("C ");

  lcd.setCursor(0,1);
  lcd.print("H:");
  lcd.print(hum);
  lcd.print("%       ");

  // ===== LOGIC FOR SPOILAGE =====
  if(gasValue > gasThreshold || temp > tempThreshold || hum > humThreshold){
    digitalWrite(RED_LED, HIGH);
    digitalWrite(GREEN_LED, LOW);
    tone(BUZZER, 1000); // Buzzer ON
    lcd.setCursor(0,1);
    lcd.print("!! FOOD SPOILED !!");
  }
  else{
    digitalWrite(RED_LED, LOW);
    digitalWrite(GREEN_LED, HIGH);
    noTone(BUZZER); // Buzzer OFF
    lcd.setCursor(0,1);
    lcd.print("Food Fresh      ");
  }

  delay(2000); // Update every 2 seconds
}

