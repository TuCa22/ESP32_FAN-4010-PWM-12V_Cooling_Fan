#include <Arduino.h>

const int fanPWM = 14;
const int freq = 25000;
const int pwmChannel = 0;
const int resolution = 8;
const int pwmValue = 255;

const int fanTach = 12;
volatile int pulseCount = 0;
uint32_t lastMillis = 0;

  void IRAM_ATTR countPulse() {
    pulseCount++;
  }

  void setup() {
    Serial.begin(115200);
    ledcSetup(pwmChannel, freq, resolution);
    ledcAttachPin(fanPWM, pwmChannel);

    pinMode(fanTach, INPUT_PULLUP);
    attachInterrupt(digitalPinToInterrupt(fanTach), countPulse, FALLING);
  }

void loop()
{
  // Cứ mỗi 1 giây (1000ms) tính toán RPM một lần
  if (millis() - lastMillis >= 1000) {
    detachInterrupt(digitalPinToInterrupt(fanTach)); // Tạm dừng ngắt để tính toán
    
    float freqTach = pulseCount; // Vì đo trong đúng 1s nên Freq = pulseCount
    float rpm = (freqTach / 2.0) * 60.0;
    
    Serial.print("Tần số xung: "); Serial.print(freqTach);
    Serial.print(" Hz | Tốc độ quạt: "); Serial.print(rpm);
    Serial.println(" RPM");
    
    pulseCount = 0;
    lastMillis = millis();
    attachInterrupt(digitalPinToInterrupt(fanTach), countPulse, FALLING);
  }
  ledcWrite(pwmChannel, pwmValue);
}