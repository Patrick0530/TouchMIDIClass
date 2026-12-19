# 打包學員材料：python tools/make_kit.py [另存一份的資料夾…]
# 產生 dist/TouchMIDI-kit.zip：firmware/（Arduino 專案）、web/（網頁，雙擊就能開）、README.txt
# web/arduino/sketches.js 是給 file:// 開網頁時用的（瀏覽器不准 fetch 本機檔），只放在 zip 裡，不進 repo
import json, shutil, sys, zipfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
DOCS, OUT = ROOT / 'docs', ROOT / 'dist' / 'TouchMIDI-kit.zip'
TOP = 'TouchMIDI-kit'

README = """水果／導電物 MIDI 鍵盤：學員材料
==========================

firmware/   五支 Arduino 程式，每個資料夾就是一個專案
web/        網頁（用 Chrome 或 Edge 打開 web/index.html）

一、準備（只要一次）
1. 安裝 Arduino IDE 2：https://www.arduino.cc/en/software
2. 開發板管理員（左邊第二個圖示）搜尋 esp32，裝「esp32」提供者 Espressif Systems（不是 Arduino ESP32 Boards），
   版本下拉選單改成 3.3.10（預設是最新版，還沒測過）。
   搜尋不到：檔案 → 偏好設定 →「額外的開發板管理員網址」貼上
   https://espressif.github.io/arduino-esp32/package_esp32_index.json
3. 板子用 USB-C 線接電腦。Windows 10/11 不用另外裝驅動（不用 CP210x、CH340）。
   第一次插要等幾秒；工具 → 連接埠 一直沒有新的 COM，多半是線只能充電，換一條。
4. 開發板選 XIAO_ESP32S3（不要選 XIAO_ESP32S3_PLUS），再把工具選單下面四項設好
   （預設值有三項是錯的，一定要改）：
     USB Mode          USB-OTG (TinyUSB)
     USB CDC On Boot   Enabled
     Upload Mode       USB-OTG CDC (TinyUSB)
     Arduino Runs On   Core 0
5. 工具 → 連接埠：選板子的 COM（拔掉再插回，多出來的那個就是）。

二、燒錄
檔案 → 開啟 → firmware/01_blink/01_blink.ino → 按上傳（→ 箭頭）。LED 閃就成功了。
依序：
  01_blink         LED 閃（D10 → 100 Ω → LED 長腳，短腳 → GND）
  02_touch_read    看一個腳的數字（D0 接水果／導電物，開序列埠監控窗）
  03_touch_led     摸水果／導電物 LED 亮（THRESHOLD 改成 02 量到的中間值）
  04_touch_serial  看六個數字、摸了出聲（配網頁 STEP 04、05）
  05_touch_midi    MIDI 鍵盤，電腦會看到 TouchMIDI（配網頁 STEP 06）
燒不進去：按住 B（BOOT）→ 按一下 R（RESET）→ 放開 B，重選連接埠再上傳，上傳完按一下 R。
板子在跑觸控程式時有時不會自動進燒錄模式，每次都卡就每次用 B＋R，這是正常的。

三、網頁
用 Chrome 或 Edge 打開 web/index.html（預設瀏覽器不是的話：右鍵 → 開啟檔案 → Chrome）。
每一頁都有「示範模式」，沒接板子也能點點看。
連板子的頁面（STEP 04、05）要先關掉 Arduino 的序列埠監控窗，不然會搶。
"""

def write_sketches(arduino_dir):
    """把 .ino 包成 sketches.js（file:// 開網頁時 index.html 讀這個）"""
    sketches = {p.stem: p.read_text(encoding='utf-8') for p in sorted((DOCS / 'arduino').glob('*/*.ino'))}
    (arduino_dir / 'sketches.js').write_text(
        '// 由 tools/make_kit.py 從 .ino 產生，給 file:// 開網頁用\nwindow.SKETCHES = ' + json.dumps(sketches, ensure_ascii=False, indent=1) + ';\n', encoding='utf-8')
    return sketches

def build():
    tmp = ROOT / 'dist' / TOP
    shutil.rmtree(tmp, ignore_errors=True)
    shutil.copytree(DOCS, tmp / 'web')
    shutil.copytree(DOCS / 'arduino', tmp / 'firmware')
    sketches = write_sketches(tmp / 'web' / 'arduino')
    (tmp / 'README.txt').write_text(README.replace('\n', '\r\n'), encoding='utf-8-sig')
    OUT.unlink(missing_ok=True)
    with zipfile.ZipFile(OUT, 'w', zipfile.ZIP_DEFLATED) as z:
        for f in sorted(tmp.rglob('*')):
            if f.is_file():
                z.write(f, f.relative_to(tmp.parent).as_posix())
    assert set(sketches) == {'01_blink', '02_touch_read', '03_touch_led', '04_touch_serial', '05_touch_midi'}, sketches.keys()
    return tmp

if __name__ == '__main__':
    print(build())
    for d in sys.argv[1:]:
        Path(d).mkdir(parents=True, exist_ok=True)
        print(shutil.copy2(OUT, d))
    print(OUT, OUT.stat().st_size, 'bytes')
