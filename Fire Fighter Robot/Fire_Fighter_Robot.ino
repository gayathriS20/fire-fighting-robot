#include <Servo.h>

// Motor driver pins (L298N)
const int IN1 = 2;
const int IN2 = 3;
const int IN3 = 4;
const int IN4 = 5;

// Flame sensors (analog)
const int sensorLeft = A0;
const int sensorCenter = A1;
const int sensorRight = A2;

// Ultrasonic sensor (HC-SR04)
const int trigPin = 9;
const int echoPin = 10;

// Pump and servo
const int pumpPin = 12;
Servo nozzleServo;

// Flame: lower value means stronger heat/light
const int fireClose = 150;
const int fireFar = 600;

// Obstacle distance in cm
const int obstacleDist = 15;

void setup()
{
    pinMode(IN1, OUTPUT);
    pinMode(IN2, OUTPUT);
    pinMode(IN3, OUTPUT);
    pinMode(IN4, OUTPUT);
    pinMode(pumpPin, OUTPUT);

    pinMode(trigPin, OUTPUT);
    pinMode(echoPin, INPUT);

    nozzleServo.attach(11);
    nozzleServo.write(90);

    digitalWrite(pumpPin, LOW);
    Serial.begin(9600);
}

void loop()
{
    int valL = analogRead(sensorLeft);
    int valC = analogRead(sensorCenter);
    int valR = analogRead(sensorRight);
    long distance = readDistanceCm();

    Serial.print("L:");
    Serial.print(valL);
    Serial.print(" C:");
    Serial.print(valC);
    Serial.print(" R:");
    Serial.print(valR);
    Serial.print(" Dist:");
    Serial.println(distance);

    // Priority 1: Fire directly ahead and close enough to extinguish
    if (valC < fireClose)
    {
        stopRobot();
        extinguishFire();
    }
    // Priority 2: Obstacle ahead
    else if (distance < obstacleDist)
    {
        avoidObstacle();
    }
    // Priority 3: Move toward the flame
    else if (valC < fireFar)
    {
        moveForward();
    }
    else if (valL < fireFar)
    {
        turnLeft();
    }
    else if (valR < fireFar)
    {
        turnRight();
    }
    else
    {
        stopRobot();
    }

    delay(50);
}

// Ultrasonic distance in cm
long readDistanceCm()
{
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);

    long duration = pulseIn(echoPin, HIGH, 25000);
    if (duration == 0)
    {
        return 400; // No echo: treat as clear path
    }

    return duration * 0.034 / 2;
}

// Obstacle avoidance: stop, turn right, continue
void avoidObstacle()
{
    stopRobot();
    delay(200);
    turnRight();
    delay(500);
    stopRobot();
}

// Movement functions
void moveForward()
{
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);
}

void turnLeft()
{
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);
}

void turnRight()
{
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, HIGH);
}

void stopRobot()
{
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, LOW);
}

// Fire extinguishing: pump on and sweep nozzle
void extinguishFire()
{
    digitalWrite(pumpPin, HIGH);

    for (int pos = 60; pos <= 120; pos += 2)
    {
        nozzleServo.write(pos);
        delay(20);
    }

    for (int pos = 120; pos >= 60; pos -= 2)
    {
        nozzleServo.write(pos);
        delay(20);
    }

    digitalWrite(pumpPin, LOW);
    nozzleServo.write(90);
}
