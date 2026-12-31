#include <Wire.h>
#include <PID_v1.h>
#include <I2Cdev.h>
#include <MPU6050_6Axis_MotionApps20.h>

// MPU6050
MPU6050 mpu;

// Motor pins
#define IN1 7
#define IN2 6
#define IN3 5
#define IN4 4

#define ENA 11
#define ENB 10

// PID variables
double setpoint = -5.0;
double input, output;

// PID tuning values
double Kp = 25.0;
double Ki = 0.0;
double Kd = 0.8;

PID myPID(&input, &output, &setpoint,
          Kp, Ki, Kd, DIRECT);

// MPU6050 variables
uint8_t devStatus;
uint16_t packetSize;
uint16_t fifoCount;

uint8_t fifoBuffer[64];

Quaternion q;
VectorFloat gravity;
float ypr[3];

// Minimum motor speed
#define MIN_ABS_SPEED 30

void setup() {

  Serial.begin(115200);

  // Motor pin configuration
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);

  stopMotors();

  // Initialize I2C
  Wire.begin();

  // Initialize MPU6050
  Serial.println("Initializing MPU6050...");

  mpu.initialize();

  if (!mpu.testConnection()) {
    Serial.println("MPU6050 connection failed!");
    while (1);
  }

  Serial.println("MPU6050 connected.");

  // Initialize DMP
  devStatus = mpu.dmpInitialize();

  if (devStatus == 0) {

    mpu.CalibrateAccel(6);
    mpu.CalibrateGyro(6);

    mpu.setDMPEnabled(true);

    packetSize = mpu.dmpGetFIFOPacketSize();

    Serial.println("DMP Ready!");

  } else {

    Serial.println("DMP Initialization Failed!");
    while (1);

  }

  // PID configuration
  myPID.SetMode(AUTOMATIC);

  myPID.SetOutputLimits(-255, 255);

  myPID.SetSampleTime(10);

  Serial.println("Self Balancing Robot Ready!");
}

void loop() {

  // Read MPU6050 FIFO
  fifoCount = mpu.getFIFOCount();

  if (fifoCount >= 1024) {

    mpu.resetFIFO();
    return;

  }

  if (fifoCount < packetSize) {
    return;
  }

  // Read sensor data
  mpu.getFIFOBytes(fifoBuffer, packetSize);

  mpu.dmpGetQuaternion(&q, fifoBuffer);

  mpu.dmpGetGravity(&gravity, &q);

  mpu.dmpGetYawPitchRoll(ypr, &q, &gravity);

  // Calculate pitch angle
  input = ypr[1] * 180 / M_PI;

  // Safety limit
  if (abs(input - setpoint) > 35) {

    stopMotors();
    return;

  }

  // Calculate PID output
  myPID.Compute();

  // Control motors
  moveMotors(output);

  // Serial monitoring
  Serial.print("Angle: ");
  Serial.print(input);

  Serial.print(" | PID: ");
  Serial.println(output);

}

// Motor control function
void moveMotors(double speed) {

  int motorSpeed = constrain(abs(speed), 0, 255);

  if (motorSpeed > 0 && motorSpeed < MIN_ABS_SPEED) {
    motorSpeed = MIN_ABS_SPEED;
  }

  if (speed > 0) {

    // Forward direction
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);

    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);

  }

  else if (speed < 0) {

    // Reverse direction
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);

    digitalWrite(IN3, LOW);
    digitalWrite(IN4, HIGH);

  }

  else {

    stopMotors();
    return;

  }

  analogWrite(ENA, motorSpeed);
  analogWrite(ENB, motorSpeed);

}

// Stop both motors
void stopMotors() {

  analogWrite(ENA, 0);
  analogWrite(ENB, 0);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);

}