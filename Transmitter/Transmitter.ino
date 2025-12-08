#include <HardwareSerial.h>
#include "src/ESP32Servo.h"

HardwareSerial RS485Serial(2);  // UART2

#define START_BYTE 0xAB
#define END_BYTE 0xCD

#define BAUD_RATE_RS 9600



#define DE 8
#define RE 3
#define DI 17
#define RO 18

struct CtrlPart {
  uint8_t Jst_X;
  uint8_t Jst_Y;
  uint8_t Jst_Sw;
  uint8_t Sw1;
  uint8_t Sw2;
};

struct CalibrationValue {
  uint8_t RJst_X_max;
  uint8_t RJst_X_middle;
  uint8_t RJst_Y_max;
  uint8_t RJst_Y_middle;
  uint8_t LJst_X_max;
  uint8_t LJst_X_middle;
  uint8_t LJst_Y_max;
  uint8_t LJst_Y_middle;
};

CalibrationValue calibrationValue = { 0, 0, 0, 0, 0, 0, 0, 0 };
struct CtrlPart LeftCtrlPart = { 4, 5, 6, 11, 12 };
struct CtrlPart RightCtrlPart = { 7, 2, 47, 48, 45 };

struct __attribute__((packed)) CtrlData {
  uint16_t right_Jst_X;
  uint16_t right_Jst_Y;
  uint8_t right_Jst_Sw;
  uint8_t right_Sw1;
  uint8_t right_Sw2;
  uint16_t left_Jst_X;
  uint16_t left_Jst_Y;
  uint8_t left_Jst_Sw;
  uint8_t left_Sw1;
  uint8_t left_Sw2;
};

// ------------ GLOBALS ------------
CtrlData packet;

Servo myServo;  // create servo object to control a servo
static const int servoPin = 14;

uint16_t minFreq = 1000;  // 1205
uint16_t maxFreq = 2000;  // 1700

int MAX_VAL = 2600;
int MIDDLE_VAL = 1300;
int MIN_VAL = 0;

void calibration() {
  //ESC.attach(MotorPin);  // func_1
  //ESC.attach(MotorPin, 1000, 2000);  // func_4
  // M1.attach(14, minFreq, maxFreq);  // func_4
  Serial.print("\t minFreq: ");
  Serial.print(minFreq);
  Serial.print("\t maxFreq: ");
  Serial.println(maxFreq);
  // myServo.attach(servoPin, minFreq, maxFreq);
  //myMotor.writeMicroseconds(0);

  //##################
  // calibrationValue.RJst_X = digitalRead(RightCtrlPart.Jst_X) - MAX_VAL / 2;
  // calibrationValue.RJst_Y = digitalRead(RightCtrlPart.Jst_X) - MAX_VAL / 2;
  // calibrationValue.LJst_X = digitalRead(LeftCtrlPart.Jst_X) - MAX_VAL / 2;
  // calibrationValue.LJst_Y = digitalRead(LeftCtrlPart.Jst_Y) - MAX_VAL / 2;

  // Serial.printf("calibrationValue.RJst_X: %d \n", calibrationValue.RJst_X);
  // Serial.printf("calibrationValue.RJst_Y: %d \n", calibrationValue.RJst_Y);
  // Serial.printf("calibrationValue.LJst_X: %d \n", calibrationValue.LJst_X);
  // Serial.printf("calibrationValue.LJst_Y: %d \n", calibrationValue.LJst_Y);
  Serial.printf("DEFAULT MIN_VAL: %d \n", MIN_VAL);
  Serial.printf("DEFAULT MIDDLE_VAL: %d \n", MIDDLE_VAL);
  Serial.printf("DEFAULT MAX_VAL: %d \n", MAX_VAL);

  for (int i = 0; i < 5; i++) {
    MIDDLE_VAL = (analogRead(RightCtrlPart.Jst_X) + analogRead(RightCtrlPart.Jst_X) + analogRead(LeftCtrlPart.Jst_X) + analogRead(LeftCtrlPart.Jst_Y)) / 4;
    Serial.printf("Arifmetic MIDDLE_VAL: %d \n", MIDDLE_VAL);
    delay(1000);
  }
  Serial.printf("SET MIDDLE_VAL: %d \n", MIDDLE_VAL);

  while (!digitalRead(RightCtrlPart.Sw1)) {
    MAX_VAL = analogRead(RightCtrlPart.Jst_Y);
    Serial.printf("Arifmetic MAX_VAL: %d \n", MAX_VAL);
    Serial.printf("digitalRead(RightCtrlPart.Sw1): %d \n", digitalRead(RightCtrlPart.Sw1));
    delay(100);
  }
  Serial.printf("SET MAX_VAL: %d \n", MAX_VAL);

  Serial.print("############# SYSTEM CALIBRATION ############# \n");
}

void setup() {
  Serial.begin(115200);                                 // USB monitoring
  RS485Serial.begin(BAUD_RATE_RS, SERIAL_8N1, RO, DI);  // TX=17, RX=16

  pinMode(RightCtrlPart.Jst_Sw, INPUT_PULLUP);
  pinMode(RightCtrlPart.Sw1, INPUT);
  pinMode(RightCtrlPart.Sw2, INPUT);

  pinMode(LeftCtrlPart.Jst_Sw, INPUT_PULLUP);
  pinMode(LeftCtrlPart.Sw1, INPUT);
  pinMode(LeftCtrlPart.Sw2, INPUT);

  pinMode(DE, OUTPUT);
  pinMode(RE, OUTPUT);
  digitalWrite(DE, HIGH);
  digitalWrite(RE, HIGH);
  // myServo.attach(servoPin);
  calibration();
  ResetData();
  delay(500);
}

void loop() {
  // mySerial.println("Hello from ESP32-A");
  // ResetData();
  input_signals(packet);
  print_gyro(packet);
  sendPacket(packet);
  // Serial.println("Sent: Hello from ESP32-A");
  delay(5);
}

void sendPacket(const CtrlData &p) {
  RS485Serial.write(START_BYTE);
  RS485Serial.write((const uint8_t *)&p, sizeof(CtrlData));
  RS485Serial.write(END_BYTE);
}

int Border_Map(int val, int lower, int middle, int upper, bool reverse) {
  val = constrain(val, lower, upper);
  if (val < middle)
    val = map(val, lower, middle, 0, 90);
  else
    val = map(val, middle, upper, 90, 180);
  return (reverse ? 180 - val : val);
}

void input_signals(CtrlData &p) {
  // int value = map(analogRead(RightCtrlPart.Jst_X), 0, MAX_VAL, 0, 180);
  // Serial.print("Anlg: ");
  // Serial.println(value);
  // myServo.write(value);

  // Serial.printf("RJst_X: %d | RJst_Y: %d | Jst_X: %d | LJst_Y: %d \n",
  //               analogRead(RightCtrlPart.Jst_X),
  //               analogRead(RightCtrlPart.Jst_Y),
  //               analogRead(LeftCtrlPart.Jst_X),
  //               analogRead(LeftCtrlPart.Jst_Y));

  p.right_Jst_X = Border_Map(analogRead(RightCtrlPart.Jst_X) - calibrationValue.RJst_X_middle, 0, MIDDLE_VAL, MAX_VAL, true);  // CH1   Note: "true" or "false" for signal direction | "true" veya "false" sinyal yönünü belirler
  p.right_Jst_Y = Border_Map(analogRead(RightCtrlPart.Jst_Y) - calibrationValue.RJst_Y_middle, 0, MIDDLE_VAL, MAX_VAL, false);  //CH2
  p.right_Jst_Sw = !digitalRead(RightCtrlPart.Jst_Sw);
  p.right_Sw1 = digitalRead(RightCtrlPart.Sw1);
  p.right_Sw2 = digitalRead(RightCtrlPart.Sw2);
  // int value = map(analogRead(LeftCtrlPart.Jst_X), 0, MAX_VAL, 0, 180);
  // int value = analogRead(35);
  // Serial.print("Anlg: ");
  // Serial.println(value);
  // myServo.write(value);
  p.left_Jst_X = Border_Map(analogRead(LeftCtrlPart.Jst_X) - calibrationValue.LJst_X_middle, 0, MIDDLE_VAL, MAX_VAL, false);
  p.left_Jst_Y = Border_Map(analogRead(LeftCtrlPart.Jst_Y) - calibrationValue.LJst_Y_middle, 0, MIDDLE_VAL, MAX_VAL, true);
  p.left_Jst_Sw = !digitalRead(LeftCtrlPart.Jst_Sw);
  p.left_Sw1 = digitalRead(LeftCtrlPart.Sw1);
  p.left_Sw2 = digitalRead(LeftCtrlPart.Sw2);
}

void ResetData() {

  packet.right_Jst_X = 127;
  packet.right_Jst_Y = 127;
  packet.right_Jst_Sw = 0;
  packet.right_Sw1 = 0;
  packet.right_Sw2 = 0;
  packet.left_Jst_X = 127;
  packet.left_Jst_Y = 127;
  packet.left_Jst_Sw = 0;
  packet.left_Sw1 = 0;
  packet.left_Sw2 = 0;
  RS485Serial.read();
}

void print_gyro(const CtrlData &gyro) {
  // Serial.print(F("Gyro{command = \""));
  // Serial.print(gyro.command_name);
  Serial.print(F("r_Jst_X = "));
  Serial.print(gyro.right_Jst_X);
  Serial.print(F(", r_Jst_Y = "));
  Serial.print(gyro.right_Jst_Y);
  Serial.print(F(", r_Jst_SW = "));
  Serial.print(gyro.right_Jst_Sw);
  Serial.print(F(", r_Sw1 = "));
  Serial.print(gyro.right_Sw1);
  Serial.print(F(", r_Sw2 = "));
  Serial.print(gyro.right_Sw2);

  Serial.print(F("\", left_Jst_X = "));
  Serial.print(gyro.left_Jst_X);
  Serial.print(F(", l_Jst_Y = "));
  Serial.print(gyro.left_Jst_Y);
  Serial.print(F(", l_Jst_Sw = "));
  Serial.print(gyro.left_Jst_Sw);
  Serial.print(F(", l_Sw1 = "));
  Serial.print(gyro.left_Sw1);
  Serial.print(F(", l_Sw2 = "));
  Serial.print(gyro.left_Sw2);
  Serial.print("\n");
}