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
  .toggle { position: relative; display: inline-block; width: 52px; height: 28px; flex-shrink: 0; }
  .toggle input { opacity: 0; width: 0; height: 0; position: absolute; }
  .knob { position: absolute; cursor: pointer; inset: 0; background: #475569; border-radius: 28px; transition: background 0.2s; }
  .knob::before { content: ''; position: absolute; height: 20px; width: 20px; left: 4px; bottom: 4px; background: #fff; border-radius: 50%; transition: transform 0.2s; box-shadow: 0 1px 3px rgba(0,0,0,0.3); }
  .toggle input:checked + .knob { background: #22c55e; }
  .toggle input:checked + .knob::before { transform: translateX(24px); }
  .toggle input:disabled + .knob { opacity: 0.5; cursor: not-allowed; }
  .toast { position: fixed; bottom: 1.5rem; right: 1.5rem; padding: 0.75rem 1.25rem; border-radius: 0.5rem; font-size: 0.875rem; font-weight: 500; opacity: 0; transition: opacity 0.3s; pointer-events: none; }
  .toast.show { opacity: 1; }
  .toast.ok { background: #16a34a; color: #fff; }
  .toast.err { background: #dc2626; color: #fff; }
  .actions { max-width: 600px; margin: 1rem auto 0; }
  .btn { background: #3b82f6; color: #fff; border: none; border-radius: 0.375rem; padding: 0.6rem 1.25rem; font-size: 0.9rem; font-weight: 600; cursor: pointer; transition: background 0.15s; width: 100%; }
  .btn:hover { background: #2563eb; }
  .btn:disabled { background: #475569; cursor: not-allowed; }
</style>
</head>
<body>
<h1>Time Machine Control</h1>
<div class="devices">
  <div class="device">
    <span class="device-id">101</span>
    <span class="device-name">tm-device-switch</span>
    <label class="toggle"><input type="checkbox" onchange="calibrate(this,101)"><span class="knob"></span></label>
  </div>
  <div class="device">
    <span class="device-id">102</span>
    <span class="device-name">tm-device-orientation</span>
    <label class="toggle"><input type="checkbox" onchange="calibrate(this,102)"><span class="knob"></span></label>
  </div>
  <div class="device">
    <span class="device-id">103</span>
    <span class="device-name">tm-device-cube</span>
    <label class="toggle"><input type="checkbox" onchange="calibrate(this,103)"><span class="knob"></span></label>
  </div>
  <div class="device">
    <span class="device-id">104</span>
    <span class="device-name">tm-device-rings</span>
    <label class="toggle"><input type="checkbox" onchange="calibrate(this,104)"><span class="knob"></span></label>
  </div>
  <div class="device">
    <span class="device-id">105</span>
    <span class="device-name">tm-device-temperature</span>
    <label class="toggle"><input type="checkbox" onchange="calibrate(this,105)"><span class="knob"></span></label>
  </div>
  <div class="device">
    <span class="device-id">106</span>
    <span class="device-name">tm-device-keycard</span>
    <label class="toggle"><input type="checkbox" onchange="calibrate(this,106)"><span class="knob"></span></label>
  </div>
</div>
<div class="actions">
  <button class="btn" onclick="travelOverride(this)">Travel Override</button>
  <button class="btn" style="margin-top:0.5rem;background:#ef4444;" onclick="resetOverride(this)">Reset Override</button>
</div>
<div class="toast" id="toast"></div>
<script>
function calibrate(el, id) {
  var state = el.checked;
  el.disabled = true;
  fetch('/calibrate?id=' + id + '&state=' + (state ? '1' : '0'))
    .then(function(r) { return r.json(); })
    .then(function(data) {
      if (data.ok) {
        showToast((state ? 'Calibrated' : 'Uncalibrated') + ' device ' + id, 'ok');
      } else {
        el.checked = !state;
        showToast('Delivery failed (device ' + id + ')', 'err');
      }
    })
    .catch(function() {
      el.checked = !state;
      showToast('Request failed', 'err');
    })
    .finally(function() { el.disabled = false; });
}
function travelOverride(btn) {
  btn.disabled = true;
  fetch('/travel')
    .then(function(r) { return r.json(); })
    .then(function(data) {
      if (data.ok) {
        showToast('Travel override sent', 'ok');
      } else {
        showToast('Travel override failed', 'err');
      }
    })
    .catch(function() { showToast('Request failed', 'err'); })
    .finally(function() { btn.disabled = false; });
}
function resetOverride(btn) {
  btn.disabled = true;
  fetch('/reset')
    .then(function(r) { return r.json(); })
    .then(function(data) {
      if (data.ok) {
        showToast('Reset override sent', 'ok');
      } else {
        showToast('Reset override failed', 'err');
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
