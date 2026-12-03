
#include <WiFi.h>
#include <WebServer.h>

// Wi-Fi Access Point
const char* ssid = "Rajan_Robotics";
const char* password = "RR123456";

// GPIO pins
const int PIR_PIN = 27;
const int LED_PIN = 18;
const int BUZZER_PIN = 19;

WebServer server(80);

bool motionDetected = false;
bool previousMotion = false;
unsigned long motionCount = 0;
unsigned long lastMotionTime = 0;

const char webpage[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>Rajan Robotics - Security Monitor</title>
  <style>
    body {
      font-family: Arial, sans-serif;
      background: #eef3f8;
      text-align: center;
      padding: 20px;
    }
    .card {
      max-width: 420px;
      margin: auto;
      background: white;
      padding: 24px;
      border-radius: 16px;
      box-shadow: 0 3px 14px #0002;
    }
    h2 { color: #172b55; }
    .status {
      font-size: 24px;
      font-weight: bold;
      margin: 20px 0;
    }
    .safe { color: green; }
    .alert { color: red; }
    .count { font-size: 30px; color: #1769aa; }
    .small { color: #666; font-size: 13px; }
  </style>
</head>
<body>
  <div class="card">
    <h2>Rajan Robotics</h2>
    <h3>ESP32 Security Monitor</h3>
    <p>Wi-Fi PIR Motion Detection</p>
    <hr>
    <div id="status" class="status">Connecting...</div>
    <p>Motion Events</p>
    <div id="count" class="count">0</div>
    <p id="last">Waiting for sensor...</p>
    <p class="small">Local Wi-Fi dashboard | No internet required</p>
  </div>

<script>
async function updateStatus() {
  try {
    const response = await fetch('/status');
    const data = await response.json();

    const status = document.getElementById('status');
    if (data.motion) {
      status.textContent = 'MOTION DETECTED!';
      status.className = 'status alert';
    } else {
      status.textContent = 'AREA CLEAR';
      status.className = 'status safe';
    }

    document.getElementById('count').textContent = data.count;
    document.getElementById('last').textContent =
      data.lastMotion ? 'Last motion: ' + data.lastMotion + ' seconds ago'
                      : 'No motion event yet';
  } catch (error) {
    document.getElementById('status').textContent = 'Connection lost';
  }
}
setInterval(updateStatus, 1000);
updateStatus();
</script>
</body>
</html>
)rawliteral";

void handleRoot() {
  server.send(200, "text/html", webpage);
}

void handleStatus() {
  unsigned long secondsAgo = 0;

  if (lastMotionTime != 0) {
    secondsAgo = (millis() - lastMotionTime) / 1000;
  }

  String json = "{";
  json += "\"motion\":";
  json += motionDetected ? "true" : "false";
  json += ",\"count\":";
  json += String(motionCount);
  json += ",\"lastMotion\":";
  json += String(secondsAgo);
  json += "}";

  server.send(200, "application/json", json);
}

void setup() {
  Serial.begin(115200);

  pinMode(PIR_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(LED_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);

  Serial.println("\nPIR sensor warming up...");
  delay(30000);  // Allow PIR sensor to stabilize

  WiFi.softAP(ssid, password);

  Serial.println("Wi-Fi Access Point Started");
  Serial.print("IP Address: ");
  Serial.println(WiFi.softAPIP());

  server.on("/", handleRoot);
  server.on("/status", handleStatus);
  server.begin();

  Serial.println("Web server started");
}

void loop() {
  server.handleClient();

  bool currentMotion = digitalRead(PIR_PIN) == HIGH;
  motionDetected = currentMotion;

  // Count only the transition from LOW to HIGH
  if (currentMotion && !previousMotion) {
    motionCount++;
    lastMotionTime = millis();
    Serial.println("Motion Detected!");
  }

  digitalWrite(LED_PIN, currentMotion ? HIGH : LOW);
  digitalWrite(BUZZER_PIN, currentMotion ? HIGH : LOW);

  previousMotion = currentMotion;
}
