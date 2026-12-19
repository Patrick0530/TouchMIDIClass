// 02 看一個腳的數字
// 水果／導電物用鱷魚夾線接 D0。上傳後按 Arduino IDE 右上角的放大鏡（序列埠監控窗）看數字，
// 旁邊的波形圖示可以看成曲線
// 手沒碰時大約多少？摸著水果／導電物時變成多少？記下來，下一步要用

const int TOUCH_PIN = D0;   // 看哪一腳；能觸控的是 D0–D5、D8–D10

void setup() {
  Serial.begin(115200);
}

void loop() {
  Serial.println(touchRead(TOUCH_PIN));   // 摸到時數字會變大
  delay(50);
}
