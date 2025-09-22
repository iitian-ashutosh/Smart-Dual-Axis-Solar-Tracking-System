#include <Servo.h>

Servo topElevationServo;
Servo bottomAzimuthServo;

int elevationAngle = 90;
int azimuthAngle = 90;

int sensorPin1 = A0; // (x,0) LDR
int sensorPin2 = A1; // (0,0) LDR
int sensorPin3 = A2; // (0,y) LDR
// int panelPin  = A3; // Unused in code
int tolerance = 120;

void setup() {
  topElevationServo.attach(9);   // Elevation Servo motor
  bottomAzimuthServo.attach(10); // Azimuth Servo motor

  pinMode(sensorPin1, INPUT);
  pinMode(sensorPin2, INPUT);
  pinMode(sensorPin3, INPUT);
  // pinMode(panelPin, INPUT); // Unused

  Serial.begin(9600);

  topElevationServo.write(elevationAngle);
  delay(1000);
  bottomAzimuthServo.write(azimuthAngle);
  delay(1000);
}

void loop() {
  // Read all sensors once per loop
  int sensorValue1 = analogRead(sensorPin1);
  int sensorValue2 = analogRead(sensorPin2);
  int sensorValue3 = analogRead(sensorPin3);

  Serial.print("Elevation LDRs: ");
  Serial.print(sensorValue1);
  Serial.print(" ");
  Serial.println(sensorValue2);

  // First Axis (Elevation)
  if (abs(sensorValue1 - sensorValue2) > tolerance) {
    if (sensorValue1 > sensorValue2) {
      elevationAngle++;
    } else {
      elevationAngle--;
    }
  }

  // Limit elevation range
  if (elevationAngle > 150) elevationAngle = 150;
  if (elevationAngle < 30)  elevationAngle = 30;

  topElevationServo.write(elevationAngle);
  delay(20);

  Serial.print("Azimuth LDRs: ");
  Serial.print(sensorValue2);
  Serial.print(" ");
  Serial.println(sensorValue3);
  Serial.println("--------------------------");

  // Second Axis (Azimuth)
  if (abs(sensorValue2 - sensorValue3) > tolerance) {
    if (sensorValue2 > sensorValue3) {
      azimuthAngle++;
    } else {
      azimuthAngle--;
    }
  }

  // Limit azimuth range
  if (azimuthAngle > 150) azimuthAngle = 150;
  if (azimuthAngle < 30)  azimuthAngle = 30;

  bottomAzimuthServo.write(azimuthAngle);
  delay(20);
}
