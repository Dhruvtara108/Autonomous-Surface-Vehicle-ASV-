/*
 * ARES Rover - ESP32 Wi-Fi controller
 *
 * Creates a Wi-Fi access point and serves a phone-friendly control page.
 * Sends F/B/L/R/S commands to the UNO over UART2 at 9600 baud.
 *
 * UART2 TX GPIO17 -> UNO D2 (SoftwareSerial RX)
 * GND             -> UNO GND
 *
 * UNO-to-ESP32 UART is intentionally not connected.
 */

#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>

const char *AP_SSID = "ARES-Rover";
const char *AP_PASSWORD = "ARESdrive2027"; // Change before field use.

constexpr int UNO_RX_PIN = 16; // Unused receive pin
constexpr int UNO_TX_PIN = 17; // Connect to UNO D2
constexpr uint32_t UNO_BAUD = 9600;

HardwareSerial unoSerial(2);
WebServer server(80);

const char CONTROL_PAGE[] PROGMEM = R"ARESHTML(
<!doctype html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,maximum-scale=1,user-scalable=no">
<title>ARES Rover Control</title>
<style>
:root{color-scheme:dark;font-family:system-ui,sans-serif}
body{margin:0;background:#101820;color:#f4f7fa;display:grid;place-items:center;min-height:100vh}
main{width:min(92vw,440px);text-align:center}
h1{letter-spacing:.08em;margin-bottom:.2rem}
p{color:#aab8c4}
.panel{background:#1b2935;padding:20px;border-radius:18px}
.grid{display:grid;grid-template-columns:repeat(3,1fr);gap:10px;margin:18px 0}
button{border:0;border-radius:14px;padding:20px 8px;font-size:1.1rem;font-weight:700;background:#2878bd;color:white;touch-action:none;user-select:none}
button:active{filter:brightness(1.3)}
.stop{background:#c43d48;grid-column:2}
input{width:100%;accent-color:#43a5ed}
#status{font-weight:700;color:#7ed6a5}
small{color:#9eacb8}
</style>
</head>
<body>
<main>
<h1>ARES ROVER</h1>
<p>Manual Wi-Fi drive console</p>
<section class="panel">
<div>Motor speed: <strong id="speedValue">160</strong> / 255</div>
<input id="speed" type="range" min="0" max="255" value="160">
<div class="grid">
<div></div><button data-move="F">▲<br>FORWARD</button><div></div>
<button data-move="L">◀<br>LEFT</button><button class="stop" id="stop">STOP</button><button data-move="R">▶<br>RIGHT</button>
<div></div><button data-move="B">▼<br>REVERSE</button><div></div>
</div>
<p id="status">Connected to controller page</p>
<small>Hold a direction to move. Release to stop. Keyboard: W/A/S/D.</small>
</section>
</main>
<script>
const speed=document.getElementById('speed');
const speedValue=document.getElementById('speedValue');
const statusText=document.getElementById('status');
let active=null, keepAlive=null;
function currentSpeed(){return Number(speed.value)}
speed.addEventListener('input',()=>speedValue.textContent=speed.value);
async function send(mode){
  try{
    const response=await fetch('/cmd?m='+mode+'&s='+currentSpeed(),{cache:'no-store'});
    if(!response.ok) throw new Error('HTTP '+response.status);
    statusText.textContent=mode==='S'?'Stopped':'Driving: '+mode;
  }catch(error){statusText.textContent='Controller communication error';}
}
function stop(){
  if(keepAlive){clearInterval(keepAlive);keepAlive=null;}
  active=null; send('S');
}
function start(mode){
  if(active===mode) return;
  if(keepAlive) clearInterval(keepAlive);
  active=mode; send(mode);
  keepAlive=setInterval(()=>{if(active)send(active)},200);
}
document.querySelectorAll('[data-move]').forEach(button=>{
  const mode=button.dataset.move;
  button.addEventListener('pointerdown',event=>{event.preventDefault();button.setPointerCapture(event.pointerId);start(mode);});
  button.addEventListener('pointerup',stop);
  button.addEventListener('pointercancel',stop);
  button.addEventListener('lostpointercapture',stop);
});
document.getElementById('stop').addEventListener('click',stop);
const keys={w:'F',a:'L',s:'B',d:'R'};
document.addEventListener('keydown',event=>{
  const mode=keys[event.key.toLowerCase()];
  if(mode && !event.repeat){event.preventDefault();start(mode);}
  if(event.key===' '){event.preventDefault();stop();}
});
document.addEventListener('keyup',event=>{
  if(keys[event.key.toLowerCase()]) stop();
});
window.addEventListener('blur',stop);
document.addEventListener('visibilitychange',()=>{if(document.hidden)stop();});
</script>
</body>
</html>
)ARESHTML";

void sendToUno(char mode, int speed) {
  speed = constrain(speed, 0, 255);
  unoSerial.print(mode);
  unoSerial.print(',');
  unoSerial.println(speed);
}

void handleRoot() {
  server.send_P(200, "text/html", CONTROL_PAGE);
}

void handleCommand() {
  if (!server.hasArg("m")) {
    server.send(400, "text/plain", "Missing movement command");
    return;
  }

  String movement = server.arg("m");
  movement.toUpperCase();
  if (movement.length() != 1) {
    server.send(400, "text/plain", "Invalid movement command");
    return;
  }

  const char mode = movement.charAt(0);
  if (mode != 'F' && mode != 'B' && mode != 'L' && mode != 'R' && mode != 'S') {
    server.send(400, "text/plain", "Unsupported movement command");
    return;
  }

  int speed = server.hasArg("s") ? server.arg("s").toInt() : 160;
  speed = constrain(speed, 0, 255);
  sendToUno(mode, speed);
  server.send(200, "text/plain", "OK");
}

void setup() {
  Serial.begin(115200);
  unoSerial.begin(UNO_BAUD, SERIAL_8N1, UNO_RX_PIN, UNO_TX_PIN);

  WiFi.mode(WIFI_AP);
  const bool apStarted = WiFi.softAP(AP_SSID, AP_PASSWORD);
  if (!apStarted) {
    Serial.println("Failed to start Wi-Fi access point");
  }

  server.on("/", HTTP_GET, handleRoot);
  server.on("/cmd", HTTP_GET, handleCommand);
  server.on("/health", HTTP_GET, []() {
    server.send(200, "text/plain", "ARES ESP32 controller online");
  });
  server.begin();

  Serial.print("Wi-Fi SSID: ");
  Serial.println(AP_SSID);
  Serial.print("Control page: http://");
  Serial.println(WiFi.softAPIP());
}

void loop() {
  server.handleClient();
  delay(2);
}
