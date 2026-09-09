#define BLYNK_PRINT Serial
#define BLYNK_TEMPLATE_ID "TMPL3VAv_iOBn"
#define BLYNK_TEMPLATE_NAME "car"
#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ----- OLED setup -----
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire,
                         OLED_RESET);

// ----- Blynk credentials -----
char auth[] = "3fJh1ixPuH427y2S72M07QGSLM2ISZXv";
char ssid[] = "Yuvi";
char pass[] = "12345678";

// ----- Motor control pins -----
#define IN1 14 // D5
#define IN2 12 // D6
#define IN3 13 // D7
#define IN4 15 // D8
#define ENA 0  // D3
#define ENB 2  // D4

// ----- Battery Monitoring -----
#define BATTERY_PIN A0
const float R1 = 100000.0;
const float R2 = 100000.0;
const float REF_VOLTAGE = 3.3;
const int ADC_MAX = 1023;
const float FULL_BATTERY_VOLTAGE = 4.2;
const float EMPTY_BATTERY_VOLTAGE = 3.0;
int motorSpeed = 150;
void setup()
{
    Serial.begin(115200);
    Blynk.begin(auth, ssid, pass);

    // Motor pin setup
    pinMode(IN1, OUTPUT);
    pinMode(IN2, OUTPUT);
    pinMode(IN3, OUTPUT);
    pinMode(IN4, OUTPUT);
    pinMode(ENA, OUTPUT);
    pinMode(ENB, OUTPUT);
    stopMotors();

    // OLED setup
    if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C))
    {
        Serial.println(F("SSD1306 allocation failed"));
        while (1)
            ;
    }

    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(WHITE);
}

// Button V1 = Forward
BLYNK_WRITE(V1)
{
    int value = param.asInt();
    if (value == 1)
        moveForward();
    else
        stopMotors();
}

// Button V2 = Reverse
BLYNK_WRITE(V2)
{
    int value = param.asInt();
    if (value == 1)
        moveBackward();
    else
        stopMotors();
}

// Slider V3 = Speed
BLYNK_WRITE(V3)
{
    motorSpeed = param.asInt();
    analogWrite(ENA, motorSpeed);
    analogWrite(ENB, motorSpeed);
    Serial.print("Speed set to: ");
    Serial.println(motorSpeed);
}
void loop()
{
    Blynk.run();
    
    // Battery monitoring

    int adcValue = analogRead(BATTERY_PIN);
    float batteryVoltage = (adcValue * REF_VOLTAGE / ADC_MAX) * ((R1 +
                                                                  R2) /
                                                                 R2);
    float batteryPercentage = ((batteryVoltage - EMPTY_BATTERY_VOLTAGE) / (FULL_BATTERY_VOLTAGE - EMPTY_BATTERY_VOLTAGE)) * 100.0;
    batteryPercentage = constrain(batteryPercentage, 0, 100);

    // Send to Blynk
    Blynk.virtualWrite(V4, batteryVoltage);    // Voltage on V4
    Blynk.virtualWrite(V5, batteryPercentage); // Percentage on V5

    // Display on OLED
    display.clearDisplay();
    display.setCursor(0, 10);
    display.setTextSize(1);
    display.print("Voltage: ");
    display.print(batteryVoltage, 2);
    display.println("V");
    display.setCursor(0, 30);
    display.setTextSize(2);
    display.print("Battery ");
    display.print((int)batteryPercentage);
    display.print("%");
    display.display();
    delay(5000);
}

// ---------- Motor Functions ----------
void moveForward()
{
    analogWrite(ENA, motorSpeed);
    analogWrite(ENB, motorSpeed);
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);
    Serial.println("Moving Forward");
}

void moveBackward()
{
    analogWrite(ENA, motorSpeed);
    analogWrite(ENB, motorSpeed);
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, HIGH);
    Serial.println("Moving Backward");
}

void stopMotors()
{
    analogWrite(ENA, 0);
    analogWrite(ENB, 0);
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, LOW);
    Serial.println("Stopped");
}
