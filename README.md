# TouchMIDIClass：香蕉 MIDI 鍵盤

用 Seeed XIAO ESP32-S3 把香蕉、葉子、鋁箔變成琴鍵：摸一下 LED 就亮，網頁會發出聲音，最後板子變成電腦認得的 USB MIDI 鍵盤。
這是給 12 歲以上初學者的電子工作坊教材，第一次用在 2026-12-20 新竹縣政府文化局「觸碰自然 玩轉科技」工作坊。

## 直接用網頁

**https://patrick0530.github.io/TouchMIDIClass/** （用 Chrome 或 Edge 打開）

網頁上每一步都有「複製程式」按鈕，貼進 Arduino IDE 就能上傳，不用下載任何檔案。

## 下載（沒有網路時）

按右上角綠色的 **Code → Download ZIP**，解壓縮後：

- **網頁**：用 Chrome 或 Edge 打開 `docs/index.html`，跟著 00–05 一步一步做。
- **程式**：`docs/arduino/` 底下每個資料夾都是一個 Arduino 專案，用 Arduino IDE 打開裡面的 `.ino`。

## 步驟

| 步驟 | 程式 | 網頁 |
|---|---|---|
| 00 Arduino IDE 設定 | | `index.html` |
| 01 第一次燒錄：小燈閃 | `01_blink` | |
| 02 摸香蕉，LED 亮 | `02_touch_led` | |
| 03 看數字 | `03_touch_serial` | `touch-scope.html` |
| 04 摸了出聲 | `03_touch_serial`（不用重燒） | `touch-sound.html` |
| 05 MIDI 鍵盤 | `04_touch_midi` | `midi-sound.html` |

每個網頁都有「示範模式」，沒接板子也能點點看。網頁要用 Chrome 或 Edge（需要 Web Serial、Web MIDI）。

## 材料（每人一份）

- Seeed XIAO ESP32-S3（不是 Plus），焊好排針
- USB-A 轉 USB-C 線（要能傳資料，只能充電的線不行）
- 小麵包板（SYB-170：17 排、沒有電源排）
- 公對公杜邦線、杜邦頭轉鱷魚夾線
- 5mm LED 一顆＋100 Ω 1/4 W 電阻一顆（棕黑棕金）
- 香蕉、葉子、鋁箔，或任何會導電的東西

## Arduino IDE 設定（設一次，四支程式都不用再改）

1. 安裝 [Arduino IDE 2](https://www.arduino.cc/en/software)。
2. 開發板管理員搜尋 `esp32`，安裝「esp32 by Espressif Systems」（3.3.10 測過）。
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
- STEP 02 的 LED：D10 → 100 Ω 電阻 → LED 長腳，LED 短腳 → GND（USB 朝上時右排第 2 格）。插反只是不亮，轉過來就好。
  麵包板接法見 `docs/img/breadboard-led.svg`。
- MIDI：裝置名稱 `BananaMIDI`，D0–D5 是 Do Re Mi Sol La 高音Do（音符 60 62 64 67 69 72），channel 1。
- 判斷摸到：比沒碰時大 10% 算摸到。按 RESET 後的半秒手不要碰，板子在量「沒碰時」的數字。

## 燒不進去？

- Windows 10/11、Mac 都不用另外裝驅動（不用 CP210x、CH340）。第一次插上要等幾秒。
- 「工具 → 連接埠」一直沒有新的 COM：多半是線只能充電，換一條。
- 還是不行：**按住 B（BOOT）→ 按一下 R（RESET）→ 放開 B**，重選連接埠再上傳，上傳完按一下 R。
- 連板子的網頁（STEP 03、04）要先關掉 Arduino 的序列埠監控窗，不然會搶。

## 打包

`python tools/make_kit.py` 會產生 `dist/TouchMIDI-kit.zip`（firmware、web、README.txt），方便發給學員。
