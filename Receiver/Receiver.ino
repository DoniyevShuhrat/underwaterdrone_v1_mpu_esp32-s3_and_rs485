#include <HardwareSerial.h>
#include "src/ESP32Servo.h"

HardwareSerial RS485Serial(2);  // UART2

#define START_BYTE 0xAB
#define END_BYTE 0xCD

#define BAUD_RATE_RS 9600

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
struct CtrlData packet;


Servo ESC, myServo;  // create servo object to control a servo
// static const int servoPin = 14;
Servo M1, M2, M3, M4, M5;

#define DE 8
#define RE 3
#define DI 17
#define RO 18

struct Motors {
  uint8_t M1;  // Horizontal Left
  uint8_t M2;  // Vertical Left    Soat bo'ylab
  uint8_t M3;  // Vertical Right   Soatga qarshi
  uint8_t M4;  // Horizontal Right
  uint8_t M5;  // Vertical Tail    Soatga qarshi
};
struct Motors MotorPin = { 14, 13, 12, 11, 10 };

#define HookMot_A 38
#define HookMot_B 39

const int startVal = 98;  //530;
const int endVal = 82;    //490;

uint16_t minFreq = 1050;  // 1205
uint16_t maxFreq = 2000;  // 1700

void calibration() {
  // ESC.attach(14, minFreq, maxFreq);
  // myServo.attach(13);
  //ESC.attach(MotorPin, 1000, 2000);  // func_4
  M1.attach(MotorPin.M1, minFreq, maxFreq);
  M2.attach(MotorPin.M2, minFreq, maxFreq);
  M3.attach(MotorPin.M3, minFreq, maxFreq);
  M4.attach(MotorPin.M4, minFreq, maxFreq);
  M5.attach(MotorPin.M5, minFreq, maxFreq);



  Serial.print("\t minFreq: ");
  Serial.print(minFreq);
  Serial.print("\t maxFreq: ");
  Serial.println(maxFreq);
  //myMotor.writeMicroseconds(0);
  digitalWrite(HookMot_A, 0);
  digitalWrite(HookMot_B, 0);

  M1.write(90);
  M2.write(90);
  M3.write(90);
  M4.write(90);
  M5.write(90);
  for (int i = 0; i < 10; i++) {
    Serial.printf("delay: %d \n", i);
    delay(1000);
  }

  // M1.write(0);
  // M2.write(0);
  // M3.write(0);
  // M4.write(0);
  // M5.write(0);
  for (int i = 0; i < 5; i++) {
    Serial.printf("delay: %d \n", i);
    delay(1000);
  }
  for (int i = 90; i < 200; i++) {
    Serial.printf("Speed: %d \n", i);
    M1.write(i);
    M2.write(i);
    M3.write(i);
    M4.write(i);
    M5.write(i);
    delay(10);
  }
  for (int i = 0; i < 5; i++) {
    Serial.printf("delay: %d \n", i);
    delay(100);
  }
  for (int i = 200; i >= 90; i--) {
    Serial.printf("Speed: %d \n", i);
    M1.write(i);
    M2.write(i);
    M3.write(i);
    M4.write(i);
    M5.write(i);
    delay(10);
  }

  for (int i = 0; i < 10; i++) {
    Serial.print(i);
    delay(100);
  }
}

void setup() {
  Serial.begin(115200);                                 // USB monitoring
  RS485Serial.begin(BAUD_RATE_RS, SERIAL_8N1, RO, DI);  // TX=16, RX=17
  pinMode(DE, OUTPUT);
  pinMode(RE, OUTPUT);
  digitalWrite(DE, LOW);
  digitalWrite(RE, LOW);
  // myservo.attach(servoPin);
  // M1.attach(servoPin);
  delay(500);
  calibration();
}

void loop() {
  if (RS485Serial.available()) {
    // String msg = mySerial.readStringUntil('\n');
    bool handler = receive(&packet);
    if (handler) {
      // Serial.println("Data Mapping qildim");
      print_gyro(packet);
      DoCommand1(packet);
      Serial.print("\n");
      // int rpm = map(Ctrl_data.right_Jst_X, 0, 1023, 0, 180);
    }
    // Serial.println(msg);
  }
}

void receiveData() {
  while (RS485Serial.available()) {
    //RS485Serial.read((char*)packet, sizeof(Ctrl_data_structure));
    receive(&packet);
    // lastRecvTime = millis();
  }
}

bool receive(CtrlData* out) {
  static enum { WAIT_START,
                READ_DATA } state = WAIT_START;
  static uint8_t buffer[sizeof(CtrlData)];
  static size_t index = 0;

  while (RS485Serial.available()) {
    uint8_t byte = RS485Serial.read();

    switch (state) {
      case WAIT_START:
        if (byte == START_BYTE) {
          index = 0;
          state = READ_DATA;
        }
        break;

      case READ_DATA:
        if (index < sizeof(CtrlData)) {
          buffer[index++] = byte;
        } else if (byte == END_BYTE) {
          memcpy(out, buffer, sizeof(CtrlData));
          state = WAIT_START;
          return true;
        } else {
          // Buzilgan paket → reset
          state = WAIT_START;
        }
        break;
    }
  }

  return false;
}


void print_gyro(const CtrlData& gyro) {
  // Serial.print(F("Gyro{command = \""));
  // Serial.print(gyro.command_name);
  ESC.write(gyro.right_Jst_X);
  myServo.write(gyro.right_Jst_Y);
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
  Serial.print("\t");
}

void DoCommand1(const CtrlData& cmd) {
  // Serial.print ("DoCommand:\t");
  // Motor_1 va Motor_4
  if (cmd.right_Jst_X > startVal) {
    GoForward_Z(cmd.right_Jst_X);
  } else if (cmd.right_Jst_X < endVal) {
    GoBack_Z(cmd.right_Jst_X);
  } else if (cmd.right_Jst_Y > startVal) {
    Rotate_Right_Z(cmd.right_Jst_Y);
  } else if (cmd.right_Jst_Y < endVal) {
    Rotate_Left_Z(cmd.right_Jst_Y);
  } else {
    STOP_M1_M4();
  }

  if (cmd.left_Sw1) {
    GoUp_Z();
  } else if (cmd.left_Sw2) {
    GoDown_Z();
  } else if (cmd.left_Jst_X > startVal) {
    Rotate_Left_Y(cmd.left_Jst_X);
  } else if (cmd.left_Jst_X < endVal) {
    Rotate_Right_Y(cmd.left_Jst_X);
  } else if (cmd.left_Jst_Y > startVal) {
    Rotate_Right_X(cmd.left_Jst_Y);
  } else if (cmd.left_Jst_Y < endVal) {
    Rotate_Left_X(cmd.left_Jst_Y);
  } else {
    STOP_M2_M3_M5();
  }

  if (cmd.right_Sw1 != 0 && cmd.right_Sw2 == 0) {
    // digitalWrite(HookMot_A, 1);
    // digitalWrite(HookMot_B, 0);
    Serial.print("Hook Open \t");
  } else if (cmd.right_Sw1 == 0 && cmd.right_Sw2 != 0) {
    // digitalWrite(HookMot_A, 0);
    // digitalWrite(HookMot_B, 1);
    Serial.print("Hook close \t");
  } else {
    // digitalWrite(HookMot_A, 0);
    // digitalWrite(HookMot_B, 0);
    Serial.print("Hook stop \t");
  }
}

// Suvdan Ko'tarilish // Chap Switch_1
void GoUp_Z() {

  int rpm = map(packet.right_Jst_X, 94, 180, 0, 170);
  Serial.print(" rpm: ");
  Serial.print(rpm);
  M1.write(rpm);  // 0..45..90..  .. 180

  M2.write(45);   // 0..45..90..  .. 180
  M3.write(135);  // 0..... 90..135..180
  M5.write(135);  // 0..... 90..135..180
  Serial.print("GoUp_Z \t");
}
// Suvga Cho'kish  // Chap Switch_2
void GoDown_Z() {
  M2.write(135);  // 0..... 90..135..180
  M3.write(45);   // 0..45..90..  .. 180
  M5.write(45);   // 0..45..90..  .. 180
  Serial.print("GoDown_Z \t");
}
// Chap tomonga aylanish, chalqoncha. LeftJoystick <=
void Rotate_Left_X(int speed) {
  M2.write(speed);   // 0..45..90..  .. 180
  M3.write(map(speed, 90, 0, 90, 180));  // 0..... 90..135..180
  M5.write(90);   // 0.. .. 90 .. .. 180
  Serial.print("Rotate_Left_X \t");
}
// O'ng tomonga aylanish, chalqoncha.  LeftJoystick =>
void Rotate_Right_X(int speed) {
  M2.write(135);  // 0..... 90..135..180
  M3.write(45);   // 0..45..90..  .. 180
  M5.write(90);   // 0.. .. 90 .. .. 180
  Serial.print("Rotate_Right_X \t");
}
// Tumshuq Yuqoriga, Dum pastga cho'kish. LeftJoystick Up
void Rotate_Right_Y(int speed) {
  M2.write(map(speed, 90, 0, 90, 180));  // 0..... 90..135..180
  M3.write(speed);   // 0..45..90..  .. 180
  M5.write(map(speed, 90, 0, 90, 180));  // 0..... 90..135..180
  Serial.print("Rotate_Right_Y \t");
}
// Tumshuq pastga cho'kish, Dum yuqoriga.  LeftJoystick Down
void Rotate_Left_Y(int speed) {
  M2.write(speed);  // 0..... 90..135..180
  M3.write(map(speed, 90, 180, 90, 0));   // 0..45..90..  .. 180
  M5.write(map(speed, 90, 180, 90, 0));   // 0..45..90..  .. 180
  Serial.print("Rotate_Left_Y \t");
}
void STOP_M2_M3_M5() {
  M2.write(90);  // 0.. ..90..  .. 180
  M3.write(90);  // 0.. ..90..  .. 180
  M5.write(90);  // 0.. ..90..  .. 180
  Serial.print("STOP_M2_M3_M5 \t");
}

// Forward RightJoystick Up
void GoForward_Z(int speed) {
  M1.write(map(speed, 90, 180, 90, 0));   // 0..45..90..  .. 180
  M4.write(speed);  // 0..... 90..135..180
  Serial.printf("GoForward_Z: speed: %d \t", speed);
}
// Back RightJoystick Down
void GoBack_Z(int speed) {
  M1.write(map(speed, 90, 0, 90, 180));  // 0..... 90..135..180
  M4.write(speed);   // 0..45..90..  .. 180
  Serial.print("GoBack_Z \t");
}

// Forward RightJoystick Up
void Rotate_Right_Z(int speed) {
  M1.write(speed);  // 0..... 90..135..180
  M4.write(speed);  // 0..... 90..135..180
  Serial.print("Rotate_Right_Z \t");
}
// Back RightJoystick Down
void Rotate_Left_Z(int speed) {
  M1.write(speed);  // 0..45..90..  .. 180
  M4.write(speed);  // 0..45..90..  ..
  Serial.print("Rotate_Left_Z \t");
}
void STOP_M1_M4() {
  M1.write(90);  // 0.. ..90..  .. 180
  M4.write(90);  // 0.. ..90..  .. 180
  Serial.print("STOP_M1_M4 \t");
}