#ifndef INDEX_HTML_H
#define INDEX_HTML_H

const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="tr">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0, user-scalable=no">
  <title>Kesis-Robot Kontrol Merkezi</title>
  <link rel="preconnect" href="https://fonts.googleapis.com">
  <link href="https://fonts.googleapis.com/css2?family=Inter:wght@300;400;500;600;700;800&family=Orbitron:wght@400;700;900&display=swap" rel="stylesheet">
  <style>
    *, *::before, *::after { margin:0; padding:0; box-sizing:border-box; }

    :root {
      --bg-primary: #06080d;
      --bg-secondary: #0c1017;
      --bg-card: rgba(14, 20, 33, 0.75);
      --border-card: rgba(0, 212, 255, 0.12);
      --accent: #00d4ff;
      --accent-glow: rgba(0, 212, 255, 0.35);
      --accent2: #7b61ff;
      --success: #00e676;
      --warning: #ffab00;
      --danger: #ff1744;
      --text-primary: #e8eaf6;
      --text-secondary: #8892a4;
      --text-muted: #4a5568;
      --radius: 16px;
      --radius-sm: 10px;
      --shadow: 0 8px 32px rgba(0,0,0,0.4);
    }

    body {
      font-family: 'Inter', sans-serif;
      background: var(--bg-primary);
      color: var(--text-primary);
      min-height: 100vh;
      overflow-x: hidden;
    }

    body::before {
      content: '';
      position: fixed;
      top: 0; left: 0; right: 0; bottom: 0;
      background:
        radial-gradient(ellipse at 20% 0%, rgba(0,212,255,0.08) 0%, transparent 50%),
        radial-gradient(ellipse at 80% 100%, rgba(123,97,255,0.06) 0%, transparent 50%);
      pointer-events: none;
      z-index: 0;
    }

    .container {
      max-width: 480px;
      margin: 0 auto;
      padding: 16px 12px 32px;
      position: relative;
      z-index: 1;
    }

    /* ===== HEADER ===== */
    .header {
      text-align: center;
      padding: 20px 0 16px;
    }
    .header h1 {
      font-family: 'Orbitron', sans-serif;
      font-size: 1.35rem;
      font-weight: 900;
      letter-spacing: 2px;
      background: linear-gradient(135deg, var(--accent), var(--accent2));
      -webkit-background-clip: text;
      -webkit-text-fill-color: transparent;
      background-clip: text;
      text-transform: uppercase;
    }
    .header .subtitle {
      font-size: 0.7rem;
      color: var(--text-muted);
      letter-spacing: 4px;
      text-transform: uppercase;
      margin-top: 4px;
    }
    .status-badge {
      display: inline-flex;
      align-items: center;
      gap: 6px;
      margin-top: 10px;
      padding: 4px 14px;
      border-radius: 20px;
      background: rgba(0,230,118,0.1);
      border: 1px solid rgba(0,230,118,0.25);
      font-size: 0.65rem;
      color: var(--success);
      font-weight: 600;
      letter-spacing: 1px;
    }
    .status-dot {
      width: 6px; height: 6px;
      border-radius: 50%;
      background: var(--success);
      animation: pulse-dot 2s infinite;
    }
    @keyframes pulse-dot {
      0%, 100% { opacity: 1; box-shadow: 0 0 0 0 rgba(0,230,118,0.5); }
      50% { opacity: 0.7; box-shadow: 0 0 0 6px rgba(0,230,118,0); }
    }

    /* ===== CARD ===== */
    .card {
      background: var(--bg-card);
      backdrop-filter: blur(20px);
      -webkit-backdrop-filter: blur(20px);
      border: 1px solid var(--border-card);
      border-radius: var(--radius);
      padding: 20px;
      margin-bottom: 14px;
      box-shadow: var(--shadow);
      transition: border-color 0.3s;
    }
    .card:hover { border-color: rgba(0,212,255,0.25); }

    .card-title {
      font-family: 'Orbitron', sans-serif;
      font-size: 0.65rem;
      font-weight: 700;
      letter-spacing: 3px;
      text-transform: uppercase;
      color: var(--accent);
      margin-bottom: 16px;
      display: flex;
      align-items: center;
      gap: 8px;
    }
    .card-title::before {
      content: '';
      width: 3px; height: 14px;
      background: linear-gradient(180deg, var(--accent), var(--accent2));
      border-radius: 2px;
    }

    /* ===== CAM PLACEHOLDER ===== */
    .cam-area {
      width: 100%;
      aspect-ratio: 16/9;
      background: linear-gradient(135deg, #0a0f1a 0%, #111827 100%);
      border-radius: var(--radius-sm);
      display: flex;
      flex-direction: column;
      align-items: center;
      justify-content: center;
      gap: 10px;
      border: 1px dashed rgba(0,212,255,0.2);
      position: relative;
      overflow: hidden;
    }
    .cam-area .cam-icon {
      font-size: 2rem;
      opacity: 0.4;
    }
    .cam-area .cam-text {
      font-size: 0.72rem;
      color: var(--text-muted);
      letter-spacing: 2px;
      text-transform: uppercase;
      font-weight: 600;
    }
    .cam-area .cam-stream {
      width: 100%;
      height: 100%;
      object-fit: cover;
      display: none;
      border-radius: var(--radius-sm);
    }
    .cam-ip-row {
      display: flex;
      gap: 8px;
      margin-top: 10px;
    }
    .cam-ip-input {
      flex: 1;
      background: rgba(255,255,255,0.04);
      border: 1px solid rgba(255,255,255,0.1);
      border-radius: 8px;
      padding: 8px 12px;
      color: var(--text-primary);
      font-size: 0.75rem;
      font-family: 'Inter', sans-serif;
      outline: none;
      transition: border-color 0.3s;
    }
    .cam-ip-input:focus { border-color: var(--accent); }
    .cam-ip-input::placeholder { color: var(--text-muted); }
    .cam-btn {
      padding: 8px 16px;
      background: linear-gradient(135deg, var(--accent), var(--accent2));
      border: none;
      border-radius: 8px;
      color: #fff;
      font-size: 0.7rem;
      font-weight: 700;
      cursor: pointer;
      letter-spacing: 1px;
      transition: transform 0.15s, box-shadow 0.3s;
    }
    .cam-btn:active { transform: scale(0.95); }

    /* ===== PROXIMITY DIAGRAM ===== */
    .proximity-wrapper {
      display: flex;
      justify-content: center;
      align-items: center;
      padding: 10px 0;
    }
    .proximity-diagram {
      position: relative;
      width: 260px;
      height: 280px;
    }

    /* Robot Body */
    .robot-body {
      position: absolute;
      top: 50%; left: 50%;
      transform: translate(-50%, -50%);
      width: 80px;
      height: 120px;
      background: linear-gradient(180deg, #1a2540 0%, #0f1829 100%);
      border: 2px solid rgba(0,212,255,0.3);
      border-radius: 12px 12px 8px 8px;
      z-index: 10;
    }
    .robot-body::before {
      content: '';
      position: absolute;
      top: 6px; left: 50%;
      transform: translateX(-50%);
      width: 24px; height: 24px;
      border-radius: 50%;
      border: 2px solid rgba(0,212,255,0.35);
      background: rgba(0,212,255,0.05);
    }
    .robot-body::after {
      content: 'R';
      position: absolute;
      top: 11px; left: 50%;
      transform: translateX(-50%);
      font-family: 'Orbitron', sans-serif;
      font-size: 0.55rem;
      color: var(--accent);
      font-weight: 900;
    }

    /* Wheels */
    .wheel {
      position: absolute;
      width: 16px;
      height: 36px;
      background: linear-gradient(180deg, #2a3550, #1a2540);
      border: 1.5px solid rgba(255,255,255,0.15);
      border-radius: 4px;
      z-index: 11;
    }
    .wheel-fl { top: calc(50% - 52px); left: calc(50% - 52px); }
    .wheel-fr { top: calc(50% - 52px); right: calc(50% - 52px); }
    .wheel-bl { bottom: calc(50% - 52px); left: calc(50% - 52px); }
    .wheel-br { bottom: calc(50% - 52px); right: calc(50% - 52px); }

    /* Sensor Zones */
    .sensor-zone {
      position: absolute;
      z-index: 5;
      display: flex;
      align-items: center;
      justify-content: center;
      transition: opacity 0.3s;
    }

    .sensor-arc {
      position: absolute;
      border-radius: 50%;
      opacity: 0.35;
      transition: all 0.5s ease;
    }

    /* Front sensor */
    .sz-front {
      top: 0; left: 50%;
      transform: translateX(-50%);
      width: 160px; height: 70px;
      flex-direction: column;
    }
    .sz-front .sensor-arc {
      bottom: 0; left: 50%; transform: translateX(-50%);
      width: 140px; height: 120px;
      border-bottom-left-radius: 0;
      border-bottom-right-radius: 0;
      clip-path: inset(50% 0 0 0);
    }
    .sz-front .dist-val {
      position: absolute;
      top: 4px;
      font-family: 'Orbitron', sans-serif;
      font-size: 0.85rem;
      font-weight: 700;
      z-index: 6;
    }
    .sz-front .dist-label {
      position: absolute;
      top: 24px;
      font-size: 0.55rem;
      color: var(--text-muted);
      text-transform: uppercase;
      letter-spacing: 2px;
      z-index: 6;
    }

    /* Back sensor */
    .sz-back {
      bottom: 0; left: 50%;
      transform: translateX(-50%);
      width: 160px; height: 70px;
      flex-direction: column;
    }
    .sz-back .sensor-arc {
      top: 0; left: 50%; transform: translateX(-50%);
      width: 140px; height: 120px;
      border-top-left-radius: 0;
      border-top-right-radius: 0;
      clip-path: inset(0 0 50% 0);
    }
    .sz-back .dist-val {
      position: absolute;
      bottom: 4px;
      font-family: 'Orbitron', sans-serif;
      font-size: 0.85rem;
      font-weight: 700;
      z-index: 6;
    }
    .sz-back .dist-label {
      position: absolute;
      bottom: 24px;
      font-size: 0.55rem;
      color: var(--text-muted);
      text-transform: uppercase;
      letter-spacing: 2px;
      z-index: 6;
    }

    /* Right sensor */
    .sz-right {
      right: 0; top: 50%;
      transform: translateY(-50%);
      width: 70px; height: 160px;
      flex-direction: column;
    }
    .sz-right .sensor-arc {
      left: 0; top: 50%; transform: translateY(-50%);
      width: 120px; height: 140px;
      border-top-left-radius: 0;
      border-bottom-left-radius: 0;
      clip-path: inset(0 0 0 50%);
    }
    .sz-right .dist-val {
      position: absolute;
      right: 4px;
      font-family: 'Orbitron', sans-serif;
      font-size: 0.75rem;
      font-weight: 700;
      z-index: 6;
      writing-mode: vertical-rl;
    }
    .sz-right .dist-label {
      position: absolute;
      right: 22px;
      font-size: 0.5rem;
      color: var(--text-muted);
      text-transform: uppercase;
      letter-spacing: 2px;
      z-index: 6;
      writing-mode: vertical-rl;
    }

    /* Left sensor */
    .sz-left {
      left: 0; top: 50%;
      transform: translateY(-50%);
      width: 70px; height: 160px;
      flex-direction: column;
    }
    .sz-left .sensor-arc {
      right: 0; top: 50%; transform: translateY(-50%);
      width: 120px; height: 140px;
      border-top-right-radius: 0;
      border-bottom-right-radius: 0;
      clip-path: inset(0 50% 0 0);
    }
    .sz-left .dist-val {
      position: absolute;
      left: 4px;
      font-family: 'Orbitron', sans-serif;
      font-size: 0.75rem;
      font-weight: 700;
      z-index: 6;
      writing-mode: vertical-lr;
      transform: rotate(180deg);
    }
    .sz-left .dist-label {
      position: absolute;
      left: 22px;
      font-size: 0.5rem;
      color: var(--text-muted);
      text-transform: uppercase;
      letter-spacing: 2px;
      z-index: 6;
      writing-mode: vertical-lr;
      transform: rotate(180deg);
    }

    .sensor-inactive { opacity: 0.25; }
    .sensor-inactive .dist-val { color: var(--text-muted) !important; }

    @keyframes pulse-arc {
      0%, 100% { opacity: 0.30; transform: translateX(-50%) scale(1); }
      50% { opacity: 0.50; transform: translateX(-50%) scale(1.04); }
    }
    .sz-front .sensor-arc { animation: pulse-arc 2.5s ease-in-out infinite; }
    @keyframes pulse-arc-back {
      0%, 100% { opacity: 0.30; transform: translateX(-50%) scale(1); }
      50% { opacity: 0.50; transform: translateX(-50%) scale(1.04); }
    }
    .sz-back .sensor-arc { animation: pulse-arc-back 2.5s ease-in-out infinite 0.5s; }

    /* ===== D-PAD ===== */
    .dpad-container {
      display: flex;
      justify-content: center;
      padding: 6px 0;
    }
    .dpad {
      display: grid;
      grid-template-areas:
        ". up ."
        "left stop right"
        ". down .";
      grid-template-columns: repeat(3, 64px);
      grid-template-rows: repeat(3, 64px);
      gap: 6px;
    }
    .dpad-btn {
      display: flex;
      align-items: center;
      justify-content: center;
      border: 1px solid rgba(0,212,255,0.2);
      border-radius: var(--radius-sm);
      background: rgba(0,212,255,0.04);
      color: var(--text-primary);
      font-size: 1.4rem;
      cursor: pointer;
      user-select: none;
      -webkit-user-select: none;
      touch-action: manipulation;
      transition: all 0.15s;
      position: relative;
      overflow: hidden;
    }
    .dpad-btn::after {
      content: '';
      position: absolute;
      inset: 0;
      background: radial-gradient(circle at center, var(--accent-glow), transparent 70%);
      opacity: 0;
      transition: opacity 0.2s;
    }
    .dpad-btn:active, .dpad-btn.active {
      background: rgba(0,212,255,0.15);
      border-color: var(--accent);
      box-shadow: 0 0 20px var(--accent-glow), inset 0 0 20px rgba(0,212,255,0.05);
      transform: scale(0.95);
    }
    .dpad-btn:active::after, .dpad-btn.active::after { opacity: 1; }

    .btn-up    { grid-area: up; }
    .btn-down  { grid-area: down; }
    .btn-left  { grid-area: left; }
    .btn-right { grid-area: right; }
    .btn-stop  {
      grid-area: stop;
      background: rgba(255,23,68,0.08);
      border-color: rgba(255,23,68,0.25);
      font-size: 0.6rem;
      font-family: 'Orbitron', sans-serif;
      font-weight: 900;
      letter-spacing: 2px;
      color: var(--danger);
    }
    .btn-stop:active, .btn-stop.active {
      background: rgba(255,23,68,0.25);
      border-color: var(--danger);
      box-shadow: 0 0 20px rgba(255,23,68,0.3);
    }

    /* ===== SLIDER GROUP ===== */
    .slider-group {
      margin-bottom: 14px;
    }
    .slider-group:last-child { margin-bottom: 0; }
    .slider-header {
      display: flex;
      justify-content: space-between;
      align-items: center;
      margin-bottom: 10px;
    }
    .slider-label {
      font-size: 0.72rem;
      font-weight: 600;
      color: var(--text-secondary);
      text-transform: uppercase;
      letter-spacing: 1px;
    }
    .slider-value {
      font-family: 'Orbitron', sans-serif;
      font-size: 0.8rem;
      font-weight: 700;
      color: var(--accent);
      min-width: 50px;
      text-align: right;
    }

    input[type="range"] {
      -webkit-appearance: none;
      appearance: none;
      width: 100%;
      height: 6px;
      border-radius: 3px;
      background: rgba(255,255,255,0.06);
      outline: none;
      cursor: pointer;
    }
    input[type="range"]::-webkit-slider-thumb {
      -webkit-appearance: none;
      appearance: none;
      width: 22px;
      height: 22px;
      border-radius: 50%;
      background: linear-gradient(135deg, var(--accent), var(--accent2));
      box-shadow: 0 0 12px var(--accent-glow);
      border: 2px solid rgba(255,255,255,0.2);
      transition: transform 0.15s, box-shadow 0.15s;
    }
    input[type="range"]::-webkit-slider-thumb:active {
      transform: scale(1.2);
      box-shadow: 0 0 20px var(--accent-glow);
    }
    input[type="range"]::-moz-range-thumb {
      width: 22px;
      height: 22px;
      border-radius: 50%;
      background: linear-gradient(135deg, var(--accent), var(--accent2));
      box-shadow: 0 0 12px var(--accent-glow);
      border: 2px solid rgba(255,255,255,0.2);
      cursor: pointer;
    }

    .slider-track {
      position: relative;
      margin-top: -3px;
    }
    .slider-ticks {
      display: flex;
      justify-content: space-between;
      padding: 6px 2px 0;
    }
    .slider-ticks span {
      font-size: 0.55rem;
      color: var(--text-muted);
      font-weight: 500;
    }

    /* ===== FOOTER ===== */
    .footer {
      text-align: center;
      padding: 12px 0;
      font-size: 0.6rem;
      color: var(--text-muted);
      letter-spacing: 1px;
    }

    /* ===== ANIMATIONS ===== */
    @keyframes fadeInUp {
      from { opacity: 0; transform: translateY(16px); }
      to   { opacity: 1; transform: translateY(0); }
    }
    .card { animation: fadeInUp 0.5s ease both; }
    .card:nth-child(2) { animation-delay: 0.08s; }
    .card:nth-child(3) { animation-delay: 0.16s; }
    .card:nth-child(4) { animation-delay: 0.24s; }
    .card:nth-child(5) { animation-delay: 0.32s; }

    /* ===== RESPONSIVE ===== */
    @media (max-width: 380px) {
      .dpad {
        grid-template-columns: repeat(3, 56px);
        grid-template-rows: repeat(3, 56px);
      }
      .proximity-diagram { width: 220px; height: 240px; }
      .robot-body { width: 66px; height: 100px; }
    }
  </style>
</head>
<body>

<div class="container">

  <!-- HEADER -->
  <div class="header">
    <h1>Kesis-Robot</h1>
    <div class="subtitle">Kontrol Merkezi</div>
    <div class="status-badge">
      <span class="status-dot"></span>
      BAĞLANTI AKTİF
    </div>
  </div>

  <!-- ESP-CAM AREA -->
  <div class="card">
    <div class="card-title">Kamera Yayını</div>
    <div class="cam-area" id="camArea">
      <img class="cam-stream" id="camStream" src="" alt="Canlı Yayın">
      <span class="cam-icon">📷</span>
      <span class="cam-text">Kamera Bağlı Değil</span>
    </div>
    <div class="cam-ip-row">
      <input type="text" class="cam-ip-input" id="camIp" placeholder="ESP-CAM IP (ör: 192.168.4.2)">
      <button class="cam-btn" onclick="connectCam()">BAĞLAN</button>
    </div>
  </div>

  <!-- PROXIMITY DIAGRAM -->
  <div class="card">
    <div class="card-title">Yakınlık Sensörleri</div>
    <div class="proximity-wrapper">
      <div class="proximity-diagram">
        <!-- Front Sensor -->
        <div class="sensor-zone sz-front" id="szFront">
          <div class="sensor-arc" id="arcFront"></div>
          <span class="dist-val" id="distFront">-- cm</span>
          <span class="dist-label">Ön</span>
        </div>
        <!-- Back Sensor -->
        <div class="sensor-zone sz-back" id="szBack">
          <div class="sensor-arc" id="arcBack"></div>
          <span class="dist-val" id="distBack">-- cm</span>
          <span class="dist-label">Arka</span>
        </div>
        <!-- Right Sensor -->
        <div class="sensor-zone sz-right sensor-inactive" id="szRight">
          <div class="sensor-arc" id="arcRight" style="background:rgba(74,85,104,0.15);"></div>
          <span class="dist-val" id="distRight">—</span>
          <span class="dist-label">Sağ</span>
        </div>
        <!-- Left Sensor -->
        <div class="sensor-zone sz-left sensor-inactive" id="szLeft">
          <div class="sensor-arc" id="arcLeft" style="background:rgba(74,85,104,0.15);"></div>
          <span class="dist-val" id="distLeft">—</span>
          <span class="dist-label">Sol</span>
        </div>

        <!-- Robot Body -->
        <div class="robot-body"></div>
        <!-- Wheels -->
        <div class="wheel wheel-fl"></div>
        <div class="wheel wheel-fr"></div>
        <div class="wheel wheel-bl"></div>
        <div class="wheel wheel-br"></div>
      </div>
    </div>
  </div>

  <!-- MOTOR CONTROL -->
  <div class="card">
    <div class="card-title">Motor Kontrol</div>
    <div class="dpad-container">
      <div class="dpad">
        <button class="dpad-btn btn-up" id="btnUp"
          ontouchstart="sendCmd('forward', this)" onmousedown="sendCmd('forward', this)"
          ontouchend="sendCmd('stop', this)" onmouseup="sendCmd('stop', this)"
          onmouseleave="sendCmd('stop', this)">▲</button>
        <button class="dpad-btn btn-left" id="btnLeft"
          ontouchstart="sendCmd('left', this)" onmousedown="sendCmd('left', this)"
          ontouchend="sendCmd('stop', this)" onmouseup="sendCmd('stop', this)"
          onmouseleave="sendCmd('stop', this)">◀</button>
        <button class="dpad-btn btn-stop" id="btnStop"
          ontouchstart="sendCmd('stop', this)" onmousedown="sendCmd('stop', this)">STOP</button>
        <button class="dpad-btn btn-right" id="btnRight"
          ontouchstart="sendCmd('right', this)" onmousedown="sendCmd('right', this)"
          ontouchend="sendCmd('stop', this)" onmouseup="sendCmd('stop', this)"
          onmouseleave="sendCmd('stop', this)">▶</button>
        <button class="dpad-btn btn-down" id="btnDown"
          ontouchstart="sendCmd('backward', this)" onmousedown="sendCmd('backward', this)"
          ontouchend="sendCmd('stop', this)" onmouseup="sendCmd('stop', this)"
          onmouseleave="sendCmd('stop', this)">▼</button>
      </div>
    </div>
  </div>

  <!-- SPEED CONTROL -->
  <div class="card">
    <div class="card-title">Hız Kontrolü</div>
    <div class="slider-group">
      <div class="slider-header">
        <span class="slider-label">Motor PWM</span>
        <span class="slider-value" id="speedVal">200</span>
      </div>
      <input type="range" min="0" max="255" value="200" id="speedSlider"
        oninput="updateSpeed(this.value)">
      <div class="slider-ticks">
        <span>0</span><span>64</span><span>128</span><span>192</span><span>255</span>
      </div>
    </div>
  </div>

  <!-- SERVO CONTROL -->
  <div class="card">
    <div class="card-title">Servo Kontrol</div>
    <div class="slider-group">
      <div class="slider-header">
        <span class="slider-label">Pan (Yatay)</span>
        <span class="slider-value" id="panVal">90°</span>
      </div>
      <input type="range" min="0" max="180" value="90" id="panSlider"
        oninput="updateServo()">
      <div class="slider-ticks">
        <span>0°</span><span>45°</span><span>90°</span><span>135°</span><span>180°</span>
      </div>
    </div>
    <div class="slider-group">
      <div class="slider-header">
        <span class="slider-label">Tilt (Dikey)</span>
        <span class="slider-value" id="tiltVal">90°</span>
      </div>
      <input type="range" min="0" max="180" value="90" id="tiltSlider"
        oninput="updateServo()">
      <div class="slider-ticks">
        <span>0°</span><span>45°</span><span>90°</span><span>135°</span><span>180°</span>
      </div>
    </div>
  </div>

  <div class="footer">KESIS-ROBOT &copy; 2026 &mdash; ESP32 KONTROL SİSTEMİ</div>
</div>

<script>
  // Prevent default touch behaviors on control elements
  document.querySelectorAll('.dpad-btn').forEach(btn => {
    btn.addEventListener('touchstart', e => e.preventDefault(), {passive:false});
  });

  // ===== MOTOR COMMAND =====
  let lastCmd = 'stop';
  function sendCmd(cmd, btn) {
    if (cmd === lastCmd && cmd !== 'stop') return;
    lastCmd = cmd;

    // Visual feedback
    document.querySelectorAll('.dpad-btn').forEach(b => b.classList.remove('active'));
    if (btn && cmd !== 'stop') btn.classList.add('active');

    fetch('/' + cmd).catch(() => {});
  }

  // ===== SPEED =====
  let speedTimer = null;
  function updateSpeed(val) {
    document.getElementById('speedVal').textContent = val;
    clearTimeout(speedTimer);
    speedTimer = setTimeout(() => {
      fetch('/speed?value=' + val).catch(() => {});
    }, 80);
  }

  // ===== SERVO =====
  let servoTimer = null;
  function updateServo() {
    const pan  = document.getElementById('panSlider').value;
    const tilt = document.getElementById('tiltSlider').value;
    document.getElementById('panVal').textContent  = pan + '\u00B0';
    document.getElementById('tiltVal').textContent = tilt + '\u00B0';
    clearTimeout(servoTimer);
    servoTimer = setTimeout(() => {
      fetch('/servo?pan=' + pan + '&tilt=' + tilt).catch(() => {});
    }, 80);
  }

  // ===== DISTANCE POLLING =====
  function getDistColor(d) {
    if (d < 0) return 'rgba(74,85,104,0.2)'; // invalid
    if (d < 30) return 'rgba(255,23,68,0.5)';
    if (d < 100) return 'rgba(255,171,0,0.4)';
    return 'rgba(0,230,118,0.3)';
  }
  function getDistTextColor(d) {
    if (d < 0) return 'var(--text-muted)';
    if (d < 30) return 'var(--danger)';
    if (d < 100) return 'var(--warning)';
    return 'var(--success)';
  }

  function updateDistUI(id, arcId, dist, active) {
    const el = document.getElementById(id);
    const arc = document.getElementById(arcId);
    if (!active) {
      el.textContent = '\u2014';
      el.style.color = 'var(--text-muted)';
      return;
    }
    if (dist < 0) {
      el.textContent = '-- cm';
      el.style.color = 'var(--text-muted)';
      arc.style.background = 'rgba(74,85,104,0.15)';
    } else {
      el.textContent = dist + ' cm';
      el.style.color = getDistTextColor(dist);
      arc.style.background = getDistColor(dist);
    }
  }

  function pollDistance() {
    fetch('/distance')
      .then(r => r.json())
      .then(d => {
        updateDistUI('distFront', 'arcFront', d.front, true);
        updateDistUI('distBack',  'arcBack',  d.back,  true);
        updateDistUI('distRight', 'arcRight', d.right, false);
        updateDistUI('distLeft',  'arcLeft',  d.left,  false);
      })
      .catch(() => {});
  }
  setInterval(pollDistance, 500);

  // ===== ESP-CAM =====
  function connectCam() {
    const ip = document.getElementById('camIp').value.trim();
    if (!ip) return;
    const url = 'http://' + ip + ':81/stream';
    const stream = document.getElementById('camStream');
    const area = document.getElementById('camArea');
    stream.src = url;
    stream.style.display = 'block';
    // Hide placeholder items
    area.querySelector('.cam-icon').style.display = 'none';
    area.querySelector('.cam-text').style.display = 'none';
  }
</script>

</body>
</html>
)rawliteral";

#endif
