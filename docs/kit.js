// 共用：連板子（Web Serial）、示範資料、發聲（Web Audio）。三個網頁都用這份。
// 用一般 <script> 載入（不是 module），從資料夾直接打開（file://）也能用；下面的名稱都是全域的
const NOTES = [60, 62, 64, 67, 69, 72];
const PIN_NAMES = ['D0', 'D1', 'D2', 'D3', 'D4', 'D5'];
const SOLFEGE = { 60: 'Do', 62: 'Re', 64: 'Mi', 65: 'Fa', 67: 'Sol', 69: 'La', 71: 'Si', 72: '高Do', 74: '高Re' };
const noteName = n => SOLFEGE[n] || `#${n}`;
const $ = s => document.querySelector(s);

// ---- 連板子：讀「:數字:數字:…」一行一行，每行呼叫 onRow([數字…]) ----
// 回傳 stop()。板子拔掉或出錯會呼叫 onEnd(訊息)
async function connectSerial(onRow, onEnd) {
  if (!('serial' in navigator)) throw new Error('這個瀏覽器不能連板子，請用 Chrome 或 Edge');
  const port = await navigator.serial.requestPort({ filters: [{ usbVendorId: 0x2886 }, { usbVendorId: 0x303a }] });
  await port.open({ baudRate: 115200 });
  const reader = port.readable.pipeThrough(new TextDecoderStream()).getReader();
  let stopped = false, buf = '';
  (async () => {
    try {
      while (true) {
        const { value, done } = await reader.read();
        if (done) break;
        buf += value;
        const lines = buf.split('\n');
        buf = lines.pop();
        for (const l of lines) {
          const t = l.trim();
          if (!t.startsWith(':')) continue;
          const row = t.slice(1).split(':').map(Number);
          if (row.length && row.every(Number.isFinite)) onRow(row);
        }
      }
    } catch (e) { if (!stopped) onEnd?.('板子斷線了：重新插好，再按一次「連接板子」'); return; }
    if (!stopped) onEnd?.('板子斷線了');
  })();
  return async () => { stopped = true; try { await reader.cancel(); await port.close(); } catch {} };
}

// ---- 示範模式：沒接板子也能看。滑鼠按住方塊＝摸到 ----
function demoSource(n, onRow, isHeld) {
  const base = Array.from({ length: n }, () => 20000 + Math.random() * 3000);
  const level = new Array(n).fill(0);
  const id = setInterval(() => {
    onRow(base.map((b, i) => {
      level[i] += ((isHeld(i) ? 1 : 0) - level[i]) * 0.35;
      return Math.round(b * (1 + level[i] * (0.6 + Math.random() * 0.15)) + (Math.random() - .5) * 40);
    }));
  }, 20);
  return () => clearInterval(id);
}

// ---- 判斷摸到：每個頻道自己的基準（沒碰時的數字），慢慢跟著環境走 ----
class Touch {
  constructor() { this.base = []; this.on = []; this.warm = 0; }
  calibrate() { this.base = []; this.on = []; this.warm = 0; }
  // 回傳每個頻道比基準大幾 %
  update(row, onPct, offPct) {
    if (this.base.length !== row.length) { this.base = row.slice(); this.on = row.map(() => false); this.warm = 0; }
    this.warm++;
    return row.map((v, i) => {
      if (this.warm < 15) this.base[i] += (v - this.base[i]) * 0.3;   // 剛連上的前 0.3 秒：只量基準
      const pct = (v - this.base[i]) / this.base[i] * 100;
      if (!this.on[i] && this.warm >= 15 && pct >= onPct) this.on[i] = true;
      else if (this.on[i] && pct < offPct) this.on[i] = false;
      if (!this.on[i] && pct < onPct / 2) this.base[i] += (v - this.base[i]) * (pct < 0 ? 0.05 : 0.002);
      return pct;
    });
  }
}

// ---- 發聲 ----
let ctx, master;
function audio() {
  if (!ctx) {
    ctx = new AudioContext();
    master = ctx.createDynamicsCompressor();
    const g = ctx.createGain();
    g.gain.value = 0.8;
    master.connect(g).connect(ctx.destination);
  }
  if (ctx.state === 'suspended') ctx.resume();
  return ctx;
}
const unlockAudio = () => audio();
const hz = n => 440 * 2 ** ((n - 69) / 12);

function tone(n, { type, attack, decay, sustain, release, vol, detune = 0, sub = false }) {
  const c = audio(), t = c.currentTime, out = c.createGain();
  out.gain.setValueAtTime(0, t);
  out.gain.linearRampToValueAtTime(vol, t + attack);
  out.gain.setTargetAtTime(vol * sustain, t + attack, decay);
  out.connect(master);
  const oscs = [0, detune, -detune].filter((d, i) => i === 0 || detune).map(d => {
    const o = c.createOscillator();
    o.type = type; o.frequency.value = hz(n); o.detune.value = d;
    o.connect(out); o.start(t); return o;
  });
  if (sub) { const o = c.createOscillator(); o.type = 'sine'; o.frequency.value = hz(n - 12); o.connect(out); o.start(t); oscs.push(o); }
  return () => {
    const e = c.currentTime;
    out.gain.cancelScheduledValues(e);
    out.gain.setValueAtTime(out.gain.value, e);
    out.gain.setTargetAtTime(0, e, release / 3);
    oscs.forEach(o => o.stop(e + release + 0.1));
  };
}

function drum(i) {
  const c = audio(), t = c.currentTime, g = c.createGain();
  g.connect(master);
  if (i % 3 === 0) {                                   // 大鼓
    const o = c.createOscillator();
    o.frequency.setValueAtTime(150, t); o.frequency.exponentialRampToValueAtTime(45, t + 0.15);
    g.gain.setValueAtTime(1, t); g.gain.exponentialRampToValueAtTime(0.001, t + 0.4);
    o.connect(g); o.start(t); o.stop(t + 0.4);
  } else {                                             // 小鼓／鈸：雜訊
    const len = i % 3 === 1 ? 0.2 : 0.08, b = c.createBuffer(1, c.sampleRate * len, c.sampleRate), d = b.getChannelData(0);
    for (let k = 0; k < d.length; k++) d[k] = Math.random() * 2 - 1;
    const s = c.createBufferSource(), f = c.createBiquadFilter();
    s.buffer = b; f.type = 'highpass'; f.frequency.value = i % 3 === 1 ? 1200 : 7000;
    g.gain.setValueAtTime(i % 3 === 1 ? 0.7 : 0.4, t); g.gain.exponentialRampToValueAtTime(0.001, t + len);
    s.connect(f).connect(g); s.start(t);
  }
  return () => {};
}

// 聲音用波形命名，不叫樂器名（聽起來不像真的樂器）
const SOUNDS = {
  '三角波': n => tone(n, { type: 'triangle', attack: 0.005, decay: 0.4, sustain: 0.15, release: 0.5, vol: 0.5, sub: true }),
  '方波': n => tone(n, { type: 'square', attack: 0.02, decay: 0.1, sustain: 0.6, release: 0.15, vol: 0.12 }),
  '鋸齒波': n => tone(n, { type: 'sawtooth', attack: 0.01, decay: 0.3, sustain: 0.5, release: 0.4, vol: 0.12, detune: 12 }),
  '正弦波': n => tone(n + 12, { type: 'sine', attack: 0.002, decay: 0.8, sustain: 0, release: 1.2, vol: 0.5 }),
  '打擊聲': (n, i) => drum(i),
};
