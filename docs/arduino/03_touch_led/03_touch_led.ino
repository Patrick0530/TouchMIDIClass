// 03 摸水果／導電物，LED 亮
// 水果／導電物接 D0，LED 跟 STEP 01 一樣接在 D10（不用拔）
// 把 THRESHOLD 改成 STEP 02 看到的「沒碰」和「摸著」中間的數字，再上傳
//   例：沒碰約 30000、摸著約 60000 → THRESHOLD 設 45000
// 一直亮 → 改大；摸了不亮 → 改小

const int TOUCH_PIN = D0;
const int LED_PIN = D10;
const uint32_t THRESHOLD = 45000;   // 門檻：一定要改成你自己量到的

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
}

void loop() {
  uint32_t v = touchRead(TOUCH_PIN);
  if (v > THRESHOLD) {
    digitalWrite(LED_PIN, HIGH);   // 比門檻大 = 摸到了
  } else {
    digitalWrite(LED_PIN, LOW);
  }
  Serial.println(v);               // 序列埠監控窗還是看得到數字，方便調門檻
  delay(20);
}
