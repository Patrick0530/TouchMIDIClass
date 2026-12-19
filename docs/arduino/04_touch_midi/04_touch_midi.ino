// 04 變成 MIDI 鍵盤：摸素材 = 按琴鍵，電腦上看到的名字是 BananaMIDI
// 素材接 D0–D5。按 RESET 後的一秒手不要碰（在量沒碰時的數字）

#if ARDUINO_USB_MODE
#error "工具 → USB Mode 要選 USB-OTG (TinyUSB)"
#endif
#if ARDUINO_RUNNING_CORE != 0
#error "工具 → Arduino Runs On 要選 Core 0"
#endif

#include "USB.h"
#include "USBMIDI.h"

USBMIDI MIDI("BananaMIDI");

const int PINS[]  = {D0, D1, D2, D3, D4, D5};
const int NOTES[] = {60, 62, 64, 67, 69, 72};   // Do Re Mi Sol La 高音Do，想換音就改這裡
const int N = 6;
const float ON  = 1.10;          // 比沒碰時大 10% → 按下
const float OFF = 1.05;          // 掉回 5% 以內 → 放開（兩個門檻，才不會一直連按）

uint32_t base[N];
bool down[N];
uint32_t downAt[N];

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, HIGH);
  MIDI.begin();
  USB.begin();
  usbOnCore0();                  // 在最下面，不用看
  delay(1000);
  for (int i = 0; i < N; i++) {
    uint64_t sum = 0;
    for (int k = 0; k < 32; k++) {
      sum += touchRead(PINS[i]);
      delay(5);
    }
    base[i] = sum / 32;
  }
}

void loop() {
  bool any = false;
  for (int i = 0; i < N; i++) {
    uint32_t v = touchRead(PINS[i]);
    if (!down[i] && v > base[i] * ON) {
      down[i] = true;
      downAt[i] = millis();
      MIDI.noteOn(NOTES[i], 100);
    } else if (down[i] && (v < base[i] * OFF || millis() - downAt[i] > 10000)) {
      if (v >= base[i] * OFF) base[i] = v;   // 按住超過 10 秒：多半是剛接上新素材，把現在當成「沒碰」
      down[i] = false;
      MIDI.noteOff(NOTES[i], 0);
    } else if (!down[i]) {
      base[i] += ((int32_t)v - (int32_t)base[i]) / 64;   // 沒碰的時候，基準慢慢跟著環境走
    }
    any |= down[i];
  }
  digitalWrite(LED_BUILTIN, any ? LOW : HIGH);   // 有按下就亮
  delay(5);
}

// ───── 以下不用看：讓 USB 只在核心 0 工作 ─────
// esp32 3.3.x 內建的 TinyUSB 有雙核心搶同一個暫存器的 bug，送幾千到幾十萬個訊息後 MIDI 會卡死。
// 上游 2026-10 修好了（tinyusb #4013），還沒進 Arduino 版。做法：把 USB 背景工作搬到核心 0，跟 USB 中斷、loop 同一核。
#include "device/usbd_pvt.h"
void usbTask(void *) {
  for (;;) tud_task();
}
void moveUsbTask(void *) {       // 在原本的 USB 工作裡執行：開新的、停掉自己
  xTaskCreatePinnedToCore(usbTask, "usbd0", 4096, NULL, configMAX_PRIORITIES - 1, NULL, 0);
  vTaskSuspend(NULL);
}
void usbOnCore0() {
  usbd_defer_func(moveUsbTask, NULL, false);
}
