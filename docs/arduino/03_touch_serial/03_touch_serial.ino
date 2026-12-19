// 03 把六個觸控腳的數字送到電腦
// 素材接 D0–D5（沒接的也沒關係），每行長這樣：:21345:20987:22010:21876:20554:21300

const int PINS[] = {D0, D1, D2, D3, D4, D5};
const int N = 6;

void setup() {
  Serial.begin(115200);
}

void loop() {
  for (int i = 0; i < N; i++) {
    Serial.print(":");
    Serial.print(touchRead(PINS[i]));
  }
  Serial.println();
  delay(20);
}
