#define BLYNK_TEMPLATE_ID "TMPL6MRqUTrcJ"
#define BLYNK_TEMPLATE_NAME "AutoDoor"
#define BLYNK_AUTH_TOKEN "1c1iyGriMupaU8ClpkGybnBxU65kRGd_"

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
#include <ESP32Servo.h>

// Thông tin Wi-Fi
char ssid[] = "LeMinh";
char pass[] = "12345678";

#define TRIG_PIN 17
#define ECHO_PIN 18

#define SERVO_PIN 25

Servo myServo;

bool autoMode = false; 
bool doorOpen = false; 

void setup() {
  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  ESP32PWM::allocateTimer(0);
  ESP32PWM::allocateTimer(1);
  ESP32PWM::allocateTimer(2);
  ESP32PWM::allocateTimer(3);
  myServo.setPeriodHertz(50); 
  myServo.attach(SERVO_PIN, 500, 2500);
  myServo.write(0);

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
  Serial.println("Kết nối Blynk hoàn tất!");

  Blynk.virtualWrite(V2, "Close");
}

BLYNK_WRITE(V1) {
  int value = param.asInt();
  if (value == 1) {
    openDoor();
  }
  else if (value == 0){
    closeDoor();
  }
}

BLYNK_WRITE(V2) {
  autoMode = param.asInt();
  Serial.print("Chế độ tự động: ");
  Serial.println(autoMode ? "ON" : "OFF");
}

void openDoor() {
  myServo.write(90); // Quay servo đến 90° (mở cửa)
  doorOpen = true;
  Blynk.virtualWrite(V0, "Open");
  Serial.println("Cửa mở");
}

void closeDoor() {
  myServo.write(0); // Quay servo về 0° (đóng cửa)
  doorOpen = false;
  Blynk.virtualWrite(V0, "Close");
  Serial.println("Cửa đóng");
}

void loop() {
  Blynk.run(); 

  long duration;
  float distance;

  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  duration = pulseIn(ECHO_PIN, HIGH);
  distance = duration * 0.034 / 2;

  Serial.print("Khoảng cách: ");
  Serial.print(distance);
  Serial.println(" cm");

  if (autoMode && distance < 10 && !doorOpen) {
    openDoor();
  } else if (autoMode && distance >= 10 && doorOpen) {
    closeDoor();
  }

  delay(500); 
}
