# TouchMIDIClass：水果／導電物 MIDI 鍵盤

用 Seeed XIAO ESP32-S3 把水果、葉子、鋁箔這些導電物變成琴鍵：摸一下 LED 就亮，網頁會發出聲音，最後板子變成電腦認得的 USB MIDI 鍵盤。
給第一次碰電子和程式的人（大約 12 歲以上），自己在家學、或拿去開課都可以。

## 需要準備

- Seeed XIAO ESP32-S3（不是 Plus），焊好排針
- USB 線，一頭 USB-C 接板子，另一頭接電腦（要能傳資料，只能充電的線不行）
- 小麵包板（例如 SYB-170：17 排、沒有電源排）
- 公對公杜邦線、杜邦頭轉鱷魚夾線
- 5mm LED 一顆＋100 Ω 1/4 W 電阻一顆（棕黑棕金）
- 水果、葉子、鋁箔，或任何會導電的東西
- 一台電腦（Windows 10/11 或 Mac），裝 Chrome 或 Edge

## 第一步：裝好 Arduino IDE 和 ESP32 環境

只要做一次。esp32 套件大約要下載 1.8 GB，網路慢的話先開始下載，等的時候可以先看後面。

1. 到 [arduino.cc/en/software](https://www.arduino.cc/en/software) 下載 **Arduino IDE 2**，安裝後打開。想要中文介面：**檔案 → 偏好設定**的 Language 改成繁體中文。
2. 點左邊第二個圖示（開發板管理員），搜尋 `esp32`。
3. 找到「**esp32** 提供者：**Espressif Systems**」（不是「Arduino ESP32 Boards」），**版本下拉選單改成 3.3.10**，再按「安裝」。這份教材是用 3.3.10 測的；預設的最新版還沒測過。

   ![開發板管理員搜尋 esp32：下面那個 Espressif Systems 才是要裝的，版本選 3.3.10](docs/img/ide-boards-manager.jpg)

   搜尋不到的話：**檔案 → 偏好設定**，在「額外的開發板管理員網址」貼上
   `https://espressif.github.io/arduino-esp32/package_esp32_index.json`，按確定後再搜尋一次。

4. 板子用 USB 線接上電腦。按上方的開發板選單 →「選擇其他開發板及連接埠」，搜尋 `xiao_esp32s3`，選 **XIAO_ESP32S3**（不要選 XIAO_ESP32S3_PLUS），右邊選板子的連接埠（拔掉再插回，多出來的那個就是）。

   ![選擇開發板：搜尋 xiao_esp32s3，選 XIAO_ESP32S3](docs/img/ide-select-board.jpg)

5. 打開**工具**選單，把下面四項設好。**預設值有三項是錯的**，一定要改；改一次就好，之後每支程式都不用再改。

   | 工具選單 | 要選 |
   |---|---|
   | USB Mode | USB-OTG (TinyUSB) |
   | USB CDC On Boot | Enabled |
   | Upload Mode | USB-OTG CDC (TinyUSB) |
   | Arduino Runs On | Core 0 |

   ![工具選單：滑到 USB Mode 會展開子選單，選 USB-OTG (TinyUSB)](docs/img/ide-tools-menu.jpg)

   USB Mode 不對，最後一步的 MIDI 程式會編譯失敗；Upload Mode 和 Core 0 沒設好，重燒時可能找不到連接埠，MIDI 用久了也會卡住。

Windows 10/11 和 Mac 都不用另外裝驅動（不用 CP210x、CH340）。

## 六個步驟

| 步驟 | 程式 | 搭配 |
|---|---|---|
| 01 第一次燒錄：LED 閃 | `01_blink` | |
| 02 看一個腳的數字 | `02_touch_read` | Arduino 的序列埠監控窗 |
| 03 摸水果／導電物，LED 亮（自己設門檻） | `03_touch_led` | |
| 04 看六個數字 | `04_touch_serial` | `touch-scope.html` |
| 05 摸了出聲 | `04_touch_serial`（不用重燒） | `touch-sound.html` |
| 06 MIDI 鍵盤 | `05_touch_midi` | `midi-sound.html`、[midi.city](https://midi.city/) |

每一步的說明、接線圖和程式都在教學網頁上。

## 教學網頁和程式

**https://patrick0530.github.io/TouchMIDIClass/** （用 Chrome 或 Edge 打開）

- 每一步都有「複製程式」按鈕，貼進 Arduino IDE 就能上傳，不用下載檔案。
- 連板子的網頁（04–06）要用 Chrome 或 Edge（需要 Web Serial、Web MIDI）。每個網頁都有「示範模式」，沒接板子也能點點看。

沒有網路時：按這頁右上角綠色的 **Code → Download ZIP**，解壓縮後

- 用 Chrome 或 Edge 打開 `docs/index.html`，網頁一樣能用。
- `docs/arduino/` 底下每個資料夾都是一個 Arduino 專案，用 Arduino IDE 打開裡面的 `.ino`。

## 接法

- 觸控腳：D0–D5 接導電物（這塊板子能觸控的腳是 D0–D5、D8–D10）。
- LED（步驟 01、03）：D10 → 100 Ω 電阻 → LED 長腳，LED 短腳 → GND（USB 朝上時右排第 2 格）。插反只是不亮，轉過來就好。
  麵包板接法見 `docs/img/breadboard-led.svg`（LED）、`breadboard-touch.svg`（加上 D0 的鱷魚夾線）。
- MIDI：裝置名稱 `TouchMIDI`，D0–D5 是 Do Re Mi Sol La 高音Do（音符 60 62 64 67 69 72），channel 1。對照表見下面「MIDI 音符號碼」。
- 判斷摸到：步驟 03 用自己量到的門檻（`THRESHOLD`）；步驟 04 之後的網頁和 MIDI 程式自動量「沒碰時」，比它大 10% 算摸到。按 RESET 後的一秒手不要碰。

## MIDI 音符號碼

MIDI 不傳聲音，只傳「按了第幾號鍵」。號碼和音的對照（粗體是程式預設用的 6 個音）：

| 唱名 | **Do** | | **Re** | | **Mi** | Fa | | **Sol** | | **La** | | Si | **高Do** |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 音名 | C4 | C♯4 | D4 | D♯4 | E4 | F4 | F♯4 | G4 | G♯4 | A4 | A♯4 | B4 | C5 |
| 號碼 | **60** | 61 | **62** | 63 | **64** | 65 | 66 | **67** | 68 | **69** | 70 | 71 | **72** |

- 預設 `60 62 64 67 69 72` 少了 Fa 和 Si，叫「五聲音階」，怎麼亂按都好聽。
- 差 1 是半音（鋼琴上緊鄰的黑白鍵），差 12 是高八度：60 是中央 Do，72 是高八度的 Do，48 是低八度。
- 想換音就改 `05_touch_midi.ino` 最上面的 `NOTES`。例：整組低八度 → 每個減 12；要 Do Re Mi Fa Sol La → `60, 62, 64, 65, 67, 69`。
- 有些軟體（例如 GarageBand、Ableton）把 60 叫 C3，名字差一號，但號碼一樣是 60。

## 燒不進去？

- 「工具 → 連接埠」一直沒有新的連接埠：多半是線只能充電，換一條。第一次插上要等幾秒。
- 還是不行：**按住 B（BOOT）→ 按一下 R（RESET）→ 放開 B**，重選連接埠再上傳，上傳完按一下 R。
- 板子在跑觸控程式時，有時候不會自動進燒錄模式；每次都卡就每次用 B＋R 上傳。
- 連板子的網頁（04、05）要先關掉 Arduino 的序列埠監控窗，不然會搶。

## 拿去開課

`python tools/make_kit.py` 會產生 `dist/TouchMIDI-kit.zip`（firmware、web、README.txt），可以放隨身碟發給學員，現場沒網路也能用。

## 簡報

[slides/2026-12-20_電子電路的世界_新竹電子工作坊.pdf](slides/2026-12-20_電子電路的世界_新竹電子工作坊.pdf)：2026-12-20 新竹縣政府文化局「觸碰自然 玩轉科技」講座＋工作坊用的簡報（169 頁）。

## 授權

- **程式和網頁**（docs/、tools/）：MIT License，見 [LICENSE](LICENSE)。可以自由使用、修改、拿去開課，保留版權聲明就好。
- **簡報 PDF**（slides/）：自己做的內容（文字、版面、圖表、講者自己的作品照片和影片）以 [CC BY-NC 4.0](https://creativecommons.org/licenses/by-nc/4.0/deed.zh-hant) 授權，轉用請標示「侯憲璋 Patrick」，不可商用。
- **簡報裡的第三方素材**：作品照片、產品照片、商標和 Wikimedia Commons 圖片不在上面的授權內，版權屬原作者／原公司，依簡報各頁和「圖片來源」頁的標示。
