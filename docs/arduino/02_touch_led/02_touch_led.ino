// 02 摸香蕉，LED 亮
// 香蕉接 D0；D10 → 100Ω 電阻 → LED 長腳，LED 短腳 → GND（插反只是不亮，轉過來就好）
// 電阻一定要串：少了它，電流沒東西擋，LED 和腳位都會過載
// 按 RESET 後的半秒手不要碰（在量沒碰時的數字）

const int TOUCH_PIN = D0;
const int LED_PIN = D10;
const float SENSITIVITY = 1.1;   // 比沒碰時大 10% 就算碰到；不靈敏就改小，例如 1.05

uint32_t base;                   // 沒碰時的數字

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  delay(500);
  uint64_t sum = 0;
  for (int i = 0; i < 32; i++) {
    sum += touchRead(TOUCH_PIN);
    delay(10);
  }
  base = sum / 32;
}

void loop() {
  uint32_t v = touchRead(TOUCH_PIN);
  digitalWrite(LED_PIN, v > base * SENSITIVITY ? HIGH : LOW);
  Serial.println(v);             // 工具 → 序列埠監控窗 可以看數字
  delay(20);
}
