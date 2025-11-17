#include <Servo.h>
#include <ESP8266WiFi.h>

#define BLYNK_TEMPLATE_ID "TMPL3HlB8uRvk"
#define BLYNK_TEMPLATE_NAME "esp"
#define BLYNK_AUTH_TOKEN "an_puTAJS62NFIaSpHLQI5lAl4s0F3p6"

#include <BlynkSimpleEsp8266.h>

char auth[] = "an_puTAJS62NFIaSpHLQI5lAl4s0F3p6";
char ssid[] = "Mr.lonely";
char pass[] = "antony....";

Servo servoMotor;
int irSensor1 = D2; // Connect first IR sensor to digital pin D2
int irSensor2 = D3; // Connect second IR sensor to digital pin D3
int buzzerPin = D6; // Connect buzzer to digital pin D6
int normalPosition = 0; // Define the normal position of the servo
int maxPosition = 180; // Define the maximum position of the servo

BlynkTimer timer;

void setup() {
  Serial.begin(9600);
  Blynk.begin(auth, ssid, pass);
  servoMotor.attach(D5); // Attach servo to pin D5
  pinMode(irSensor1, INPUT);
  pinMode(irSensor2, INPUT);
  pinMode(buzzerPin, OUTPUT); // Set buzzer pin as output
  timer.setInterval(1000L, checkSensors);
}

void loop() {
  Blynk.run();
  timer.run();
}

void checkSensors() {
  int sensor1Value = digitalRead(irSensor1);
  int sensor2Value = digitalRead(irSensor2);

  if (sensor1Value == LOW || sensor2Value == LOW) { // If either sensor detects an obstacle
    activateBuzzer();
    if (sensor1Value == LOW) {
      rotateServo(90);
      Blynk.virtualWrite(V1, 90); // Send angle information to Blynk app
      Blynk.logEvent("garageopened","Someone has entered your Garage be alert"); // Send notification to Blynk app
        digitalWrite(buzzerPin, HIGH); // Turn on the buzzer
        delay(1000); // Buzz for 1 second
        digitalWrite(buzzerPin, LOW); // Turn off the buzzer
    } else {
      rotateServo(180);
      Blynk.virtualWrite(V1, 180); // Send angle information to Blynk app
      Blynk.logEvent("garageopened","Someone has entered your Garage be alert"); // Send notification to Blynk app
      digitalWrite(buzzerPin, HIGH); // Turn on the buzzer
      delay(1000); // Buzz for 1 second
      digitalWrite(buzzerPin, LOW); // Turn off the buzzer
    }
  }
}

void activateBuzzer() {
  digitalWrite(buzzerPin, HIGH); // Turn on the buzzer
  delay(1000); // Buzz for 1 second
  digitalWrite(buzzerPin, LOW); // Turn off the buzzer
}

void rotateServo(int angle) {
  servoMotor.write(angle);
  delay(500); // Delay to allow servo to reach the desired angle
}

BLYNK_WRITE(V2) { // When Button Widget is pressed
  int isButtonOn = param.asInt();
  if (isButtonOn == 1) {
    rotateServo(normalPosition); // Move servo to normal position
    Blynk.virtualWrite(V1, normalPosition); // Update Blynk app with normal position
  }
}
BLYNK_WRITE(V0) { // When Button Widget is pressed
  int isButtonOn = param.asInt();
  if (isButtonOn == 1) {
    rotateServo(maxPosition); // Move servo to max position
    Blynk.virtualWrite(V1, maxPosition); // Update Blynk app with max position
  }
}
