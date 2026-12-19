// 01 第一次燒錄：讓板子上的小燈閃
// 開發板選 XIAO_ESP32S3；工具選單照網頁第一步設好（之後四支程式都不用再改）

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
}

void loop() {
  digitalWrite(LED_BUILTIN, LOW);   // XIAO 的小燈是 LOW 亮
  delay(500);
  digitalWrite(LED_BUILTIN, HIGH);
  delay(500);
}
