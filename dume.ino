#include <ESP32Servo.h>

Servo baseServo;
Servo armServo;

#define BASE_PIN 18
#define ARM_PIN 19

int baseAngle = 0;
int armAngle = 0;

void setup() {

  Serial.begin(115200);

  baseServo.setPeriodHertz(50);
  armServo.setPeriodHertz(50);

  baseServo.attach(BASE_PIN, 500, 2400);
  armServo.attach(ARM_PIN, 500, 2400);

  baseServo.write(baseAngle);
  armServo.write(armAngle);

  Serial.println("DUM-E SERVO MANUAL CONTROL");
  Serial.println("--------------------------");
  Serial.println("Enter commands:");
  Serial.println("B45 = Base servo to 45 degrees");
  Serial.println("A90 = Arm servo to 90 degrees");
  Serial.println("B0  = Base servo to 0 degrees");
  Serial.println("A0  = Arm servo to 0 degrees");
  Serial.println("--------------------------");
}

void loop() {

  if (Serial.available()) {

    String command = Serial.readStringUntil('\n');

    command.trim();
    command.toUpperCase();

    if (command.length() < 2) {
      return;
    }

    int angle = command.substring(1).toInt();

    if (command.charAt(0) == 'B') {

      if (angle >= 0 && angle <= 45) {

        baseAngle = angle;
        baseServo.write(baseAngle);

        Serial.print("Base Servo: ");
        Serial.print(baseAngle);
        Serial.println(" degrees");

      } else {
        Serial.println("Base angle must be 0-45");
      }
    }

    else if (command.charAt(0) == 'A') {

      if (angle >= 0 && angle <= 90) {

        armAngle = angle;
        armServo.write(armAngle);

        Serial.print("Arm Servo: ");
        Serial.print(armAngle);
        Serial.println(" degrees");

      } else {
        Serial.println("Arm angle must be 0-90");
      }
    }

    else {
      Serial.println("Invalid command. Use B or A.");
    }
  }
}