# TouchMIDIClass：水果／導電物 MIDI 鍵盤

用 Seeed XIAO ESP32-S3 把水果、葉子、鋁箔這些導電物變成琴鍵：摸一下 LED 就亮，網頁會發出聲音，最後板子變成電腦認得的 USB MIDI 鍵盤。
這是給 12 歲以上初學者的電子工作坊教材，第一次用在 2026-12-20 新竹縣政府文化局「觸碰自然 玩轉科技」工作坊。

## 直接用網頁

**https://patrick0530.github.io/TouchMIDIClass/** （用 Chrome 或 Edge 打開）

網頁上每一步都有「複製程式」按鈕，貼進 Arduino IDE 就能上傳，不用下載任何檔案。

## 下載（沒有網路時）

按右上角綠色的 **Code → Download ZIP**，解壓縮後：

- **網頁**：用 Chrome 或 Edge 打開 `docs/index.html`，跟著 00–06 一步一步做。
- **程式**：`docs/arduino/` 底下每個資料夾都是一個 Arduino 專案，用 Arduino IDE 打開裡面的 `.ino`。

## 步驟

| 步驟 | 程式 | 網頁 |
|---|---|---|
| 00 Arduino IDE 設定 | | `index.html` |
| 01 第一次燒錄：LED 閃 | `01_blink` | |
| 02 看一個腳的數字 | `02_touch_read` | Arduino 序列埠監控窗 |
| 03 摸水果／導電物，LED 亮（自己設門檻） | `03_touch_led` | |
| 04 看六個數字 | `04_touch_serial` | `touch-scope.html` |
| 05 摸了出聲 | `04_touch_serial`（不用重燒） | `touch-sound.html` |
| 06 MIDI 鍵盤 | `05_touch_midi` | `midi-sound.html` |

每個網頁都有「示範模式」，沒接板子也能點點看。網頁要用 Chrome 或 Edge（需要 Web Serial、Web MIDI）。

## 材料（每人一份）

- Seeed XIAO ESP32-S3（不是 Plus），焊好排針
- USB-A 轉 USB-C 線（要能傳資料，只能充電的線不行）
- 小麵包板（SYB-170：17 排、沒有電源排）
- 公對公杜邦線、杜邦頭轉鱷魚夾線
- 5mm LED 一顆＋100 Ω 1/4 W 電阻一顆（棕黑棕金）
- 水果、葉子、鋁箔，或任何會導電的東西

## Arduino IDE 設定（設一次，每支程式都不用再改）

1. 安裝 [Arduino IDE 2](https://www.arduino.cc/en/software)。
2. 開發板管理員（左邊第二個圖示）搜尋 `esp32`，安裝「esp32 by Espressif Systems」，版本選 3.3.10。
   搜尋不到的話：檔案 → 偏好設定 →「額外的開發板管理員網址」貼上 `https://espressif.github.io/arduino-esp32/package_esp32_index.json`。
3. **工具 → 開發板 → esp32 → XIAO_ESP32S3**，再把下面四項設好：

| 工具選單 | 要選 |
|---|---|
| USB Mode | USB-OTG (TinyUSB) |
| USB CDC On Boot | Enabled |
| Upload Mode | USB-OTG CDC (TinyUSB) |
| Arduino Runs On | Core 0 |

Upload Mode 和 Core 0 沒設好的話，重燒時會找不到 COM，MIDI 用久了也會卡住。

## 接法

- 觸控腳：D0–D5 接素材（這塊板子能觸控的腳是 D0–D5、D8–D10）。
- LED（STEP 01、03）：D10 → 100 Ω 電阻 → LED 長腳，LED 短腳 → GND（USB 朝上時右排第 2 格）。插反只是不亮，轉過來就好。
  麵包板接法見 `docs/img/breadboard-led.svg`（LED）、`breadboard-touch.svg`（加上 D0 的鱷魚夾線）。
- MIDI：裝置名稱 `TouchMIDI`，D0–D5 是 Do Re Mi Sol La 高音Do（音符 60 62 64 67 69 72），channel 1。
- 判斷摸到：STEP 03 用自己量到的門檻（`THRESHOLD`）；STEP 04 之後的網頁和 MIDI 程式自動量「沒碰時」，比它大 10% 算摸到。按 RESET 後的一秒手不要碰。

## 燒不進去？

- Windows 10/11、Mac 都不用另外裝驅動（不用 CP210x、CH340）。第一次插上要等幾秒。
- 「工具 → 連接埠」一直沒有新的 COM：多半是線只能充電，換一條。
- 還是不行：**按住 B（BOOT）→ 按一下 R（RESET）→ 放開 B**，重選連接埠再上傳，上傳完按一下 R。
- 板子在跑觸控程式時，有時候不會自動進燒錄模式；每次都卡就每次用 B＋R 上傳。
- 連板子的網頁（STEP 04、05）要先關掉 Arduino 的序列埠監控窗，不然會搶。

## 打包

`python tools/make_kit.py` 會產生 `dist/TouchMIDI-kit.zip`（firmware、web、README.txt），方便發給學員。

## 授權

MIT License，見 [LICENSE](LICENSE)。可以自由使用、修改、拿去開課，保留版權聲明就好。
