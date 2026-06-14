// SM Innovative Ideas 
//Title:- All in One Robobt 
//Video Link:-https://youtu.be/1ksuXmTJYYo?si=Ry-L61bu5HgbHCoA
// Note:- IR mapping function (REPLACE hex values after capture)
//Movement buttons (replace these with the hex values YOU copy from Serial Monitor)


#include <SoftwareSerial.h>
#include <IRremote.h>

SoftwareSerial BT_Serial(2, 3); // RX, TX
const int RECV_PIN = A5;

// Motor driver pins
#define enA 10
#define in1 9
#define in2 8
#define in3 7
#define in4 6
#define enB 5

// Other sensors / servo
#define servo A4
#define R_S A0
#define L_S A1
#define echo A2
#define trigger A3

// Variables
int distance_L, distance_F = 30, distance_R;
long distance;
int set = 20;

int bt_ir_data;
int Speed = 130;
int mode = 0;

void setup() {
  pinMode(R_S, INPUT);
  pinMode(L_S, INPUT);
  pinMode(echo, INPUT);
  pinMode(trigger, OUTPUT);
  pinMode(enA, OUTPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);
  pinMode(enB, OUTPUT);
  pinMode(servo, OUTPUT);

  Serial.begin(9600);
  BT_Serial.begin(9600);

  IrReceiver.begin(RECV_PIN, ENABLE_LED_FEEDBACK);

  for (int angle = 70; angle <= 140; angle += 5) servoPulse(servo, angle);
  for (int angle = 140; angle >= 0; angle -= 5) servoPulse(servo, angle);
  for (int angle = 0; angle <= 70; angle += 5) servoPulse(servo, angle);
  delay(500);
}

void loop() {
  if (IrReceiver.decode()) {
    unsigned long irCode = IrReceiver.decodedIRData.decodedRawData;

    Serial.print("0x");
    Serial.println(irCode, HEX);

    bt_ir_data = IRremote_data(irCode);

    IrReceiver.resume();
    delay(100);
  }

  if (BT_Serial.available() > 0) {
    bt_ir_data = BT_Serial.read();
    Serial.print("BT Data: ");
    Serial.println(bt_ir_data);
    if (bt_ir_data > 20) Speed = bt_ir_data;
  }

  if (bt_ir_data == 8) { mode = 0; Stop(); }
  else if (bt_ir_data == 9) { mode = 1; Speed = 130; }
  else if (bt_ir_data == 10) { mode = 2; Speed = 255; }

  analogWrite(enA, Speed);
  analogWrite(enB, Speed);

  if (mode == 0) {
    if (bt_ir_data == 1) forword();
    else if (bt_ir_data == 2) backword();
    else if (bt_ir_data == 3) turnLeft();
    else if (bt_ir_data == 4) turnRight();
    else if (bt_ir_data == 5) Stop();
    else if (bt_ir_data == 6) { turnLeft(); delay(400); bt_ir_data = 5; }
    else if (bt_ir_data == 7) { turnRight(); delay(400); bt_ir_data = 5; }
  }

  if (mode == 1) {
    if ((digitalRead(R_S) == 0) && (digitalRead(L_S) == 0)) forword();
    else if ((digitalRead(R_S) == 1) && (digitalRead(L_S) == 0)) turnRight();
    else if ((digitalRead(R_S) == 0) && (digitalRead(L_S) == 1)) turnLeft();
    else Stop();
  }

  if (mode == 2) {
    distance_F = Ultrasonic_read();
    Serial.print("S=");
    Serial.println(distance_F);
    if (distance_F > set) forword();
    else Check_side();
  }

  delay(10);
}

// === IR mapping function (REPLACE hex values after capture) =======
//Movement buttons (replace these with the hex values YOU copy from Serial Monitor)

int IRremote_data(unsigned long code) {
       if (code == 0x3880) return 1;  // Forward
  else if (code == 0x2883) return 2;  // Backward
  else if (code == 0x3886) return 3;  // Left
  else if (code == 0x2885) return 4;  // Right
  else if (code == 0x389E) return 5;  // Stop
  
  else if (code == 0x28A2) return 8;  // Button 1 → Manual Mode 
  else if (code == 0x38A4) return 9;  // Button 2 → Line following Mode 
  else if (code == 0x28A7) return 10; // Button 3 → Obstacle avoid Mode 
  else return 0;
}

void servoPulse (int pin, int angle) {
  int pwm = (angle * 11) + 500;
  digitalWrite(pin, HIGH);
  delayMicroseconds(pwm);
  digitalWrite(pin, LOW);
  delay(50);
}

long Ultrasonic_read() {
  digitalWrite(trigger, LOW);
  delayMicroseconds(2);
  digitalWrite(trigger, HIGH);
  delayMicroseconds(10);
  distance = pulseIn(echo, HIGH);
  return distance / 29 / 2;
}

void compareDistance() {
  if (distance_L > distance_R) turnLeft();
  else if (distance_R > distance_L) turnRight();
  else { backword(); delay(300); turnRight(); delay(600); }
}

void Check_side() {
  Stop();
  delay(100);
  for (int angle = 70; angle <= 140; angle += 5) servoPulse(servo, angle);
  delay(300);
  distance_L = Ultrasonic_read();
  delay(100);
  for (int angle = 140; angle >= 0; angle -= 5) servoPulse(servo, angle);
  delay(500);
  distance_R = Ultrasonic_read();
  delay(100);
  for (int angle = 0; angle <= 70; angle += 5) servoPulse(servo, angle);
  delay(300);
  compareDistance();
}

void forword() {
  digitalWrite(in1, HIGH); digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);  digitalWrite(in4, HIGH);
}

void backword() {
  digitalWrite(in1, LOW); digitalWrite(in2, HIGH);
  digitalWrite(in3, HIGH); digitalWrite(in4, LOW);
}

void turnRight() {
  digitalWrite(in1, LOW); digitalWrite(in2, HIGH);
  digitalWrite(in3, LOW); digitalWrite(in4, HIGH);
}

void turnLeft() {
  digitalWrite(in1, HIGH); digitalWrite(in2, LOW);
  digitalWrite(in3, HIGH); digitalWrite(in4, LOW);
}

void Stop() {
  digitalWrite(in1, LOW); digitalWrite(in2, LOW);
  digitalWrite(in3, LOW); digitalWrite(in4, LOW);
}
