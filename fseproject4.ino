#include <SoftwareSerial.h>

const int MQ135_PIN = A0;
const int GREEN_LED_PIN = 9; 
const int RED_LED_PIN = 8;   

const int BT_RX_PIN = 10;    
const int BT_TX_PIN = 11;    

SoftwareSerial btSerial(BT_RX_PIN, BT_TX_PIN);


int gasThreshold = 450;

unsigned long lastUpdate = 0;
const unsigned long UPDATE_INTERVAL = 1000; 

void setup() {
  Serial.begin(9600);
  btSerial.begin(9600);

  pinMode(GREEN_LED_PIN, OUTPUT);
  pinMode(RED_LED_PIN, OUTPUT);


  digitalWrite(GREEN_LED_PIN, HIGH);
  digitalWrite(RED_LED_PIN, LOW);

  Serial.println("AirAware MQ-135 + LEDs + HC-05 started");
  btSerial.println("AirAware connected");
}

void loop() {
  unsigned long now = millis();

  if (now - lastUpdate >= UPDATE_INTERVAL) {
    lastUpdate = now;

    int sensorValue = analogRead(MQ135_PIN);
    float voltage = sensorValue * (5.0 / 1023.0);
    bool badAir = (sensorValue > gasThreshold);

    if (badAir) {
      digitalWrite(RED_LED_PIN, HIGH);
      digitalWrite(GREEN_LED_PIN, LOW);
    } else {
      digitalWrite(GREEN_LED_PIN, HIGH);
      digitalWrite(RED_LED_PIN, LOW);
    }

    String statusText = badAir ? "BAD AIR" : "NORMAL AIR";

    Serial.print("Raw: ");
    Serial.print(sensorValue);
    Serial.print(" | V: ");
    Serial.print(voltage, 2);
    Serial.print(" V | ");
    Serial.println(statusText);

    
    btSerial.print("Raw: ");
    btSerial.print(sensorValue);
    btSerial.print(" | V: ");
    btSerial.print(voltage, 2);
    btSerial.print("V | ");
    btSerial.println(statusText);
  }
}