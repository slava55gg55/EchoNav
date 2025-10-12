#include <Arduino.h>

#define SERVO_PIN 13
#define TRIG_PIN 26
#define ECHO_PIN 25

int channel = 0; // канал для PWM

void setup() {
  Serial.begin(115200);

  // Настройка PWM для серво (50 Гц)
  ledcSetup(channel, 50, 16);
  ledcAttachPin(SERVO_PIN, channel);

  // Ультразвук
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  Serial.println("Тест сервопривода и ультразвука запущен");
}

void loop() {
  // Проход серво от 0 до 180 и обратно
  for (int angle = 0; angle <= 180; angle += 5) {
    int duty = map(angle, 0, 180, 1638, 8192); // 500–2500 мкс при 16 битах
    ledcWrite(channel, duty);
    delay(20);
    Serial.print("Угол: ");
    Serial.print(angle);
    Serial.print("  Расстояние: ");
    Serial.println(readDistance());
  }

  for (int angle = 180; angle >= 0; angle -= 5) {
    int duty = map(angle, 0, 180, 1638, 8192);
    ledcWrite(channel, duty);
    delay(20);
    Serial.print("Угол: ");
    Serial.print(angle);
    Serial.print("  Расстояние: ");
    Serial.println(readDistance());
  }
}

float readDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 40000); // таймаут 40 мс
  float distance = duration * 0.0343 / 2;
  return distance;
}
