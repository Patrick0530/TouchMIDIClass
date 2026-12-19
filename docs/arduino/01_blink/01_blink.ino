// 01 第一次燒錄：LED 一閃一閃
// 接法：D10 → 100Ω 電阻 → LED 長腳，LED 短腳 → GND（看網頁的麵包板圖）
// LED 插反只是不亮，轉過來就好

const int LED_PIN = D10;   // LED 接在哪一腳；想換腳就改這裡，例如 D9

void setup() {
  pinMode(LED_PIN, OUTPUT);
}

void loop() {
  digitalWrite(LED_PIN, HIGH);   // 亮
  delay(500);                    // 等 0.5 秒
  digitalWrite(LED_PIN, LOW);    // 暗
  delay(500);
}
