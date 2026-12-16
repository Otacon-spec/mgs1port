#!/usr/bin/env node
/*
 * webrun.js - run the wasm build in headless Chrome via the DevTools protocol
 * (no npm dependencies: Node's built-in fetch/WebSocket). Captures the console
 * and screenshots; can inject key presses. Used as the PC port smoke test.
 *
 *   node webrun.js [--seconds N] [--shots 5,10] [--every S] [--out dir]
 *                  [--url URL] [--keys "12:Enter,14:ArrowDown"]
 *
 * Expects an HTTP server serving pc_port/build-wasm on 127.0.0.1:8765.
 */
const { spawn } = require('child_process');
const fs = require('fs');
const path = require('path');
const os = require('os');

const args = process.argv.slice(2);
const opt = (n, d) => { const i = args.indexOf('--' + n); return i >= 0 ? args[i + 1] : d; };
const seconds = parseFloat(opt('seconds', '20'));
const url = opt('url', 'http://127.0.0.1:8765/mgs.html');
const outDir = opt('out', '/tmp/mgs_webrun');
const every = parseFloat(opt('every', '0'));
let shots = opt('shots', '').split(',').filter(Boolean).map(Number);
if (every > 0) for (let t = every; t < seconds; t += every) shots.push(t);
const pauseAt = parseFloat(opt('pause', '0'));
const keys = opt('keys', '').split(',').filter(Boolean).map(s => {
  const [t, k, hold] = s.split(':');
  return { t: parseFloat(t), k, hold: parseFloat(hold || '0.15') };
});
const chrome = process.env.CHROME || '/Applications/Google Chrome 2.app/Contents/MacOS/Google Chrome';
const port = 9300 + Math.floor(Math.random() * 500);

const KEYMAP = {
  Enter: { code: 'Enter', key: 'Enter', vk: 13 }, Space: { code: 'Space', key: ' ', vk: 32 },
  ArrowUp: { code: 'ArrowUp', key: 'ArrowUp', vk: 38 }, ArrowDown: { code: 'ArrowDown', key: 'ArrowDown', vk: 40 },
  ArrowLeft: { code: 'ArrowLeft', key: 'ArrowLeft', vk: 37 }, ArrowRight: { code: 'ArrowRight', key: 'ArrowRight', vk: 39 },
  Escape: { code: 'Escape', key: 'Escape', vk: 27 },
};
for (const c of 'ABCDEFGHIJKLMNOPQRSTUVWXYZ') KEYMAP[c] = { code: 'Key' + c, key: c.toLowerCase(), vk: c.charCodeAt(0) };

const sleep = ms => new Promise(r => setTimeout(r, ms));

(async () => {
  fs.mkdirSync(outDir, { recursive: true });
  const log = fs.createWriteStream(path.join(outDir, 'console.log'));
  /* --profile DIR keeps the browser profile (and so the IndexedDB memory cards) between runs */
  const keepProfile = !!opt('profile', '');
  const profile = opt('profile', '') || fs.mkdtempSync(path.join(os.tmpdir(), 'mgsweb-'));
  fs.mkdirSync(profile, { recursive: true });
  const proc = spawn(chrome, [
    '--headless=new', `--remote-debugging-port=${port}`, `--user-data-dir=${profile}`,
    '--use-angle=metal', '--enable-webgl', '--ignore-gpu-blocklist', '--enable-unsafe-swiftshader',
    '--disable-background-timer-throttling', '--disable-renderer-backgrounding', '--disable-backgrounding-occluded-windows',
    '--autoplay-policy=no-user-gesture-required', '--window-size=800,700', 'about:blank',
  ], { stdio: 'ignore' });

  let target;
  for (let i = 0; i < 100 && !target; i++) {
    await sleep(100);
    try {
      const list = await (await fetch(`http://127.0.0.1:${port}/json/list`)).json();
      target = list.find(t => t.type === 'page');
    } catch (e) { /* not up yet */ }
  }
  if (!target) { console.error('chrome did not start'); proc.kill(); if (!keepProfile) fs.rmSync(profile, { recursive: true, force: true }); process.exit(1); }

  const ws = new WebSocket(target.webSocketDebuggerUrl);
  await new Promise(r => ws.addEventListener('open', r));
  let id = 0;
  const pending = new Map();
  const send = (method, params = {}) => Promise.race([new Promise(res => {
    const i = ++id; pending.set(i, res);
    ws.send(JSON.stringify({ id: i, method, params }));
  }), sleep(8000).then(() => ({ timeout: method }))]);
  const t0 = Date.now();
  const stamp = () => ((Date.now() - t0) / 1000).toFixed(2).padStart(7);
  ws.addEventListener('message', ev => {
    const m = JSON.parse(ev.data);
    if (m.id && pending.has(m.id)) { pending.get(m.id)(m.result || m.error); pending.delete(m.id); return; }
    if (m.method === 'Runtime.consoleAPICalled') {
      const text = m.params.args.map(a => a.value !== undefined ? a.value : (a.description || a.type)).join(' ');
      log.write(`[${stamp()}] ${m.params.type}: ${text}\n`);
    } else if (m.method === 'Runtime.exceptionThrown') {
      const d = m.params.exceptionDetails;
      log.write(`[${stamp()}] EXCEPTION: ${d.text} ${d.exception ? d.exception.description : ''}\n`);
    } else if (m.method === 'Debugger.paused') {
      const fr = m.params.callFrames.map(f => `    at ${f.functionName || '?'} (${f.url.split('/').pop()}:${f.location.lineNumber}:${f.location.columnNumber})`);
      log.write(`[${stamp()}] PAUSED:\n${fr.join('\n')}\n`);
      send('Debugger.resume');
    } else if (m.method === 'Inspector.targetCrashed') {
      log.write(`[${stamp()}] TARGET CRASHED\n`);
    }
  });
  await send('Runtime.enable');
  await send('Page.enable');
  await send('Inspector.enable');
  if (pauseAt > 0) await send('Debugger.enable');
  await send('Page.navigate', { url });

  const events = [];
  shots.forEach(s => events.push({ t: s, shot: true }));
  keys.forEach(k => events.push({ t: k.t, key: k }));
  if (pauseAt > 0) events.push({ t: pauseAt, pause: true });
  events.sort((a, b) => a.t - b.t);
  const snap = async name => {
    const r = await send('Page.captureScreenshot', { format: 'png' });
    if (r && r.data) {
      const f = path.join(outDir, name);
      fs.writeFileSync(f, Buffer.from(r.data, 'base64'));
      log.write(`[${stamp()}] screenshot ${f}\n`);
    }
  };
  for (const ev of events) {
    const wait = ev.t * 1000 - (Date.now() - t0);
    if (wait > 0) await sleep(wait);
    if (ev.pause) {
      await send('Debugger.pause');
      await sleep(2000);
    } else if (ev.shot) {
      await snap(`shot_${ev.t.toFixed(1).padStart(6, '0')}.png`);
    } else {
      const k = KEYMAP[ev.key.k] || { code: ev.key.k, key: ev.key.k, vk: 0 };
      const base = { code: k.code, key: k.key, windowsVirtualKeyCode: k.vk, nativeVirtualKeyCode: k.vk };
      await send('Runtime.evaluate', { expression: 'document.getElementById("canvas") && document.getElementById("canvas").focus()' });
      await send('Input.dispatchKeyEvent', { type: 'keyDown', ...base });
      await sleep(ev.key.hold * 1000);
      await send('Input.dispatchKeyEvent', { type: 'keyUp', ...base });
      log.write(`[${stamp()}] key ${ev.key.k}\n`);
    }
  }
  const rest = seconds * 1000 - (Date.now() - t0);
  if (rest > 0) await sleep(rest);
  await snap('final.png');
  ws.close();
  proc.kill();
  log.end();
  /* a throwaway profile caches the disc images: hundreds of MB per run */
  setTimeout(() => {
    if (!keepProfile) { try { fs.rmSync(profile, { recursive: true, force: true }); } catch (e) { /* still locked */ } }
    process.exit(0);
  }, 1500);
})();
