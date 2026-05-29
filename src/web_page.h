#pragma once

const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>Time Machine Control</title>
<style>
  * { box-sizing: border-box; margin: 0; padding: 0; }
  body { font-family: -apple-system, BlinkMacSystemFont, 'Segoe UI', sans-serif; background: #0f172a; color: #e2e8f0; padding: 2rem; }
  h1 { font-size: 1.75rem; font-weight: 700; margin-bottom: 1.5rem; color: #f1f5f9; text-align: center; }
  .devices { display: grid; gap: 0.75rem; max-width: 600px; margin: 0 auto; }
  .device { display: flex; align-items: center; background: #1e293b; border: 1px solid #334155; border-radius: 0.5rem; padding: 1rem 1.25rem; gap: 1rem; }
  .device-id { font-size: 0.75rem; font-weight: 600; color: #64748b; width: 2.5rem; }
  .device-name { flex: 1; font-size: 0.95rem; font-weight: 500; }
  button { background: #3b82f6; color: #fff; border: none; border-radius: 0.375rem; padding: 0.5rem 1rem; font-size: 0.85rem; font-weight: 600; cursor: pointer; transition: background 0.15s; }
  button:hover { background: #2563eb; }
  button:disabled { background: #475569; cursor: not-allowed; }
  .toast { position: fixed; bottom: 1.5rem; right: 1.5rem; padding: 0.75rem 1.25rem; border-radius: 0.5rem; font-size: 0.875rem; font-weight: 500; opacity: 0; transition: opacity 0.3s; pointer-events: none; }
  .toast.show { opacity: 1; }
  .toast.ok { background: #16a34a; color: #fff; }
  .toast.err { background: #dc2626; color: #fff; }
</style>
</head>
<body>
<h1>Time Machine Control</h1>
<div class="devices">
  <div class="device">
    <span class="device-id">101</span>
    <span class="device-name">tm-device-switch</span>
    <button onclick="calibrate(this, 101)">Calibrate</button>
  </div>
  <div class="device">
    <span class="device-id">102</span>
    <span class="device-name">tm-device-orientation</span>
    <button onclick="calibrate(this, 102)">Calibrate</button>
  </div>
  <div class="device">
    <span class="device-id">103</span>
    <span class="device-name">tm-device-cube</span>
    <button onclick="calibrate(this, 103)">Calibrate</button>
  </div>
  <div class="device">
    <span class="device-id">104</span>
    <span class="device-name">tm-device-rings</span>
    <button onclick="calibrate(this, 104)">Calibrate</button>
  </div>
  <div class="device">
    <span class="device-id">105</span>
    <span class="device-name">tm-device-temperature</span>
    <button onclick="calibrate(this, 105)">Calibrate</button>
  </div>
  <div class="device">
    <span class="device-id">106</span>
    <span class="device-name">tm-device-keycard</span>
    <button onclick="calibrate(this, 106)">Calibrate</button>
  </div>
</div>
<div class="toast" id="toast"></div>
<script>
function calibrate(btn, id) {
  btn.disabled = true;
  fetch('/calibrate?id=' + id)
    .then(function(r) { return r.json(); })
    .then(function(data) {
      if (data.ok) {
        showToast('Calibrated device ' + id, 'ok');
      } else {
        showToast('Delivery failed (device ' + id + ')', 'err');
      }
    })
    .catch(function() { showToast('Request failed', 'err'); })
    .finally(function() { btn.disabled = false; });
}
function showToast(msg, type) {
  var t = document.getElementById('toast');
  t.textContent = msg;
  t.className = 'toast ' + type + ' show';
  setTimeout(function() { t.className = 'toast'; }, 2500);
}
</script>
</body>
</html>
)rawliteral";
