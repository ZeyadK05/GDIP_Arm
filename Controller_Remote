//Last Edited 02/12/2026 by Zeyad Karima
//Next update will be: LCD screen functions for data reading, check buttons
//completed: added LCD library and finalized joystick commands

#include <esp_now.h>
#include <WiFi.h>
#include <LiquidCrystal_I2C.h>

const int lcdColumns = 16;
const int lcdRows = 2;
LiquidCrystal_I2C lcd(0x27, lcdColumns, lcdRows);

const int pot = 35;
const int pot2 = 32;
const int pot3 = 34;
const int pot4 = 36;
const int but = 25;  //change stupid fucking pin idiot
const int button1 = 18;
const int button2 = 33;
int counter = 0;
int closer = 0;
int prevbut = 0;
int sec = 0;

uint8_t broadcastAddress[] = { 0xA4, 0xF0, 0x0F, 0x83, 0xA0, 0x30 };
typedef struct struct_message {
  int a;
  int b;
  int c;
  int d;
  int e;
  int f;
} struct_message;

// Create a struct_message called myData
struct_message myData;

esp_now_peer_info_t peerInfo;

// callback when data is sent
void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {
  // Serial.print("\r\nLast Packet Send Status:\t");
  //Serial.println(status == ESP_NOW_SEND_SUCCESS ? "Delivery Success" : "Delivery Fail");
}

void setup() {

  Serial.begin(115200);
  pinMode(pot, INPUT);
  pinMode(pot2, INPUT);
  pinMode(pot3, INPUT);
  pinMode(pot4, INPUT);
  pinMode(button1, INPUT);
  pinMode(button2, INPUT);
  pinMode(but, INPUT_PULLUP);
  WiFi.mode(WIFI_STA);
  // Init ESP-NOW
  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }

  esp_now_register_send_cb(esp_now_send_cb_t(OnDataSent));

  memcpy(peerInfo.peer_addr, broadcastAddress, 6);
  peerInfo.channel = 0;
  peerInfo.encrypt = false;

  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    Serial.println("Failed to add peer");
    return;
  }
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Hello, World!");
  delay(1000);
}

void loop() {

  if (digitalRead(button1) == 1) {
    sec = millis();
    while (digitalRead(button1) == 1) {
    }
    if (millis() - sec > 400) {
      counter = 1;
    }

  } else if (digitalRead(button2) == 1) {
    sec = millis();
    while (digitalRead(button2) == 1) {
    }
    if (millis() - sec > 400) {
      counter = 2;
    }
  } else {
    counter = 0;
  }

  myData.a = analogRead(pot);
  myData.b = analogRead(pot2);
  myData.e = analogRead(pot3);
  myData.f = analogRead(pot4);
  myData.c = 0;
  myData.d = digitalRead(but);
  Serial.println(myData.a);
  Serial.println(myData.b);
  Serial.println(myData.f);
  Serial.println(myData.e);


  esp_err_t result = esp_now_send(broadcastAddress, (uint8_t *)&myData, sizeof(myData));

  delay(50);
}
