//Last Edited 02/10/2026 by Zeyad Karima
//Next update will be: modifications to small movements and testing of recording function
//completed: servo movements and adjustments completed

#include <ESP32Servo.h>
#include <esp_now.h>
#include <WiFi.h>

typedef struct struct_message {
  int a;
  int b;
  int c;
  int d;
  int e;
  int f;
} struct_message;

struct_message myData;

const int SERVO_PIN_1 = 19;
const int SERVO_PIN_2 = 18;
const int SERVO_PIN_3 = 17;
const int SERVO_PIN_4 = 16;
const int SERVO_PIN_5 = 4;
const int SERVO_PIN_6 = 2;
const int Buzzer = 12;

int Record1[500];
int Record2[500];
int Record3[500];
int Record4[500];
int Record5[500];

int i = 0;
int position = 0;
int prevServ2 = 0;
int prevServ1 = 0;
int closeflag = 0;
int record = 0;
int amount = 0;
int position_avg = 0;
int position2 = 0;
int position3 = 0;
int position4 = 0;
int but = 0;
int closed = 0;
int position_avg2 = 0;
int servo_out = 0;
int servo_out2 = 0;
int position_avg3 = 0;
int position_avg4 = 0;
int servo_out4 = 0;
int servo_out3 = 0;
int pot = 0;
int pot2 = 0;
int pot3 = 0;
int pot4 = 0;
int record_button = 0;

Servo Base;
Servo Base_Lift;
Servo Elbow;
Servo Arm;
Servo Wrist;
Servo Claw;

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);
  if (esp_now_init() != ESP_OK) {
    return;
  }
  Base.attach(SERVO_PIN_1);
  Base_Lift.attach(SERVO_PIN_2);
  Elbow.attach(SERVO_PIN_3);
  Arm.attach(SERVO_PIN_4);
  Wrist.attach(SERVO_PIN_5);
  Claw.attach(SERVO_PIN_6);
  pinMode(Buzzer, OUTPUT);
  esp_now_register_recv_cb(esp_now_recv_cb_t(OnDataRecv));
}

void OnDataRecv(const uint8_t *mac, const uint8_t *incomingData, int len) {

  //when data is recieved from remote plot to variables
  memcpy(&myData, incomingData, sizeof(myData));
  pot = myData.b;
  pot2 = myData.a;
  record_button = myData.c;
  but = myData.d;
  pot3 = myData.f;
  pot4 = myData.e;

  //Checking when button is pressed to close and open claw
  if (but == 0) {
    closeflag = 1;
  }
  if (but == 1 && closeflag == 1) {
    if (closed == 0) {
      closed = 180;
    } else {
      closed = 0;
    }
    Claw.write(closed);
    closeflag = 0;
  }

  //Check if button is pressed to record or ouptput recording
  if (record_button == 1) {
    if (record == 0) {
      record = 1;
    } else {
      record = 2;
    }
  } else if (record_button == 2) {
    Out_Record();
  }
  //plotting and filtering of values
  position = map(pot, -200, 4095, -10, 10);
  position = (position * 0.2) + (position_avg * 0.8);
  position_avg = position;
  if (position == -1) {
    position = 0;
  }
  position2 = map(pot2, 0, 4095, -10, 10);
  position2 = (position2 * 0.2) + (position_avg2 * 0.8);
  position_avg2 = position2;
  if (position2 == -1) {
    position2 = 0;
  }
  position4 = map(pot4, 0, 4095, -10, 10);
  position4 = (position4 * 0.2) + (position_avg4 * 0.8);
  position_avg4 = position4;
  if (position4 == -1) {
    position4 = 0;
  }
  position3 = map(pot3, 100, 4095, -10, 10);
  position3 = (position3 * 0.2) + (position_avg3 * 0.8);
  position_avg3 = position3;
  if (position3 == -1) {
    position3 = 0;
  }
  servo_out = constrain(position + servo_out, -300, 300);
  servo_out2 = constrain(position2 + servo_out2, -300, 30);
  servo_out3 = constrain(position3 + servo_out3, -200, 100);
  servo_out4 = constrain(position4 + servo_out4, -200, 100);
  Base.write(-(map(servo_out, -300, 300, 0, 150) - 150));
  if (servo_out2 > -200) {
    Base_Lift.write(-(map(servo_out2, -200, 150, 0, 90) - 90));
    Elbow.write(-(map(servo_out2, -300, 150, 0, 90) - 90));
  } else {
    Elbow.write(map(servo_out2, -300, -200, 0, 70));
  }
  //Serial.println(map(servo_out2, -300, 150, 0, 90));
   Arm.write(-(map(servo_out3, -200, 100, 0, 130) - 130));
   Wrist.write(map(servo_out4, -200, 100, 0, 130));
  //delay(10);

  //recording function
  if (record == 1 || record == 2) {
    Record1[i] = servo_out;
    Record2[i] = servo_out2;
    Record3[i] = closed;
    Record4[i] = servo_out3;
    Record5[i] = servo_out4;
    if (i == 500 || record == 2) {
      Serial.println("wayyyyyy too much bro");
      if (record == 2) {
        amount = i;
      } else {
        amount = 500;
      }
      record = 0;
      i = 0;
      Out_Record();
    }
    i++;
  }
}


void Out_Record() {
  //output of recording function
  for (int f = 0; f < amount; f++) {
    Base.write(-(map(Record1[f], -300, 300, 0, 150) - 150));
    Base_Lift.write(-(map(Record2[f], -200, 150, 0, 90) - 90));
    Elbow.write(-(map(Record2[f], -200, 100, 0, 160) - 160));
    Arm.write(-(map(Record4[f], -300, 250, 0, 130) - 130));
    Wrist.write(map(Record5[f], -300, 300, 0, 130));
    Claw.write(Record3[f]);
    delay(50);
  }
}

void loop() {
  //Serial.print("servo_out1:");
  //Serial.println(servo_out);

  //Serial.print("servo_out3:");
  //Serial.println(servo_out3);
  //// Serial.print("servo_out4:");
  //// Serial.println(servo_out4);
}
