#include <WiFi.h>
#include <WiFiAP.h>
#include <WiFiClient.h>
#include <WebServer.h>
#include <ESPmDNS.h>
#include <ArduinoJson.h>

// AP Mode Credentials
const char* apSSID = "ESP32-Ultrasonic"; // Replace with your desired AP SSID
const char* apPassword = "password123"; // Replace with your desired AP password (min 8 characters)

WebServer server(80);

const int trigPin = 16;
const int echoPin = 17;

bool powerState = true;
bool useFeet = false;

long duration;
int distance;

long readUltrasonicDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  duration = pulseIn(echoPin, HIGH);
  return (duration * 0.034 / 2);
}

void handleSensorData() {
  if (!powerState) {
    DynamicJsonDocument doc(128);
    doc["error"] = "Device Off";
    String output;
    serializeJson(doc, output);
    server.send(503, "application/json", output);
    return;
  }

  long dist = readUltrasonicDistance();

  DynamicJsonDocument doc(128);

  if (dist == 0) {
    doc["error"] = "Sensor read error";
    String output;
    serializeJson(doc, output);
    server.send(500, "application/json", output);
  } else {
    doc["distance"] = dist;
    doc["useFeet"] = useFeet;
    String output;
    serializeJson(doc, output);
    server.send(200, "application/json", output);
  }
  delay(2000);
}

void handlePowerToggle() {
  powerState = !powerState;
  String response = "{\"power\": " + String(powerState ? "true" : "false") + "}";
  server.send(200, "application/json", response);
}

void handleUnitToggle() {
  useFeet = !useFeet;
  String response = "{\"useFeet\": " + String(useFeet ? "true" : "false") + "}";
  server.send(200, "application/json", response);
}

void handleRoot() {
  String html = R"rawliteral(
    <!DOCTYPE html>
    <html>
    <head>
      <meta name="viewport" content="width=device-width, initial-scale=1.0">
      <title>Ultrasonic Sensor Dashboard</title>
      <meta charset="UTF-8">
      <link rel="stylesheet" href="https://stackpath.bootstrapcdn.com/bootstrap/4.5.2/css/bootstrap.min.css">
      <link rel="stylesheet" href="https://cdnjs.cloudflare.com/ajax/libs/font-awesome/5.15.1/css/all.min.css">
      <style>
        body { font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif; background-color: #f0f0f0; color: #333; margin: 0; padding: 0; transition: background-color 0.5s ease, color 0.5s ease; display: flex; flex-direction: column; align-items: center; }
        .dashboard { width: 90%; max-width: 800px; margin: 30px 0; padding: 30px; background-color: #e0e0e0; border-radius: 15px; box-shadow: 0 10px 20px rgba(0, 0, 0, 0.15); transition: background-color 0.5s ease; }
        h1 { text-align: center; margin-bottom: 30px; color: #007bff; transition: color 0.5s ease; }
        .sensor-container { display: flex; justify-content: space-around; flex-wrap: wrap; margin-bottom: 20px; }
        .sensor-card { text-align: center; padding: 25px; border-radius: 12px; box-shadow: 0 4px 8px rgba(0, 0, 0, 0.1); transition: box-shadow 0.3s ease; background-color: #f9f9f9; width: 45%; min-width: 250px; }
        .sensor-card:hover { box-shadow: 0 8px 16px rgba(0, 0, 0, 0.15); }
        .sensor-icon { font-size: 3em; margin-bottom: 15px; color: #007bff; transition: color 0.5s ease; }
        .sensor-value { font-size: 2em; font-weight: 600; color: #28a745; transition: color 0.5s ease; }
        .sensor-unit { font-size: 1em; color: #6c757d; transition: color 0.5s ease; }
        .toggle-button { display: block; width: 150px; margin: 25px auto; padding: 15px; border: none; border-radius: 10px; color: black; font-weight: 600; cursor: pointer; transition: background-color 0.3s ease, transform 0.2s; background-color: yellow;}
        .theme-toggle { background-color: #007bff; }
        .power-toggle.on { background-color: #28a745; }
        .power-toggle.off { background-color: #dc3545; }
        .toggle-button:hover { transform: scale(1.05); }
        .dark-mode { background-color: #1a1a1a; color: #d4d4d4; }
        .dark-mode .dashboard, .dark-mode .sensor-card { background-color: #252525; }
        .dark-mode .theme-toggle { background-color: #3498db; }
        .error-message { color: #dc3545; text-align: center; margin-top: 10px; }
        .dimmed { filter: brightness(0.6); }
        .disabled { pointer-events: none; opacity: 0.6; }
        @keyframes fadeIn { from { opacity: 0; } to { opacity: 1; } }
        .fade-in { animation: fadeIn 0.5s ease; }
        .color-scale {
          width: 100%;
          height: 25px;
          background: linear-gradient(to right, #00ff00, #ffff00, #ff8000, #ff0000);
          margin-top: 25px;
          border-radius: 12px;
          position: relative;
        }
        .color-scale-arrow {
          position: absolute;
          bottom: -25px;
          width: 0;
          height: 0;
          border-left: 10px solid transparent;
          border-right: 10px solid transparent;
          border-top: 15px solid black;
          border-bottom: 10px solid transparent;
        }
        .color-scale-labels {
          display: flex;
          flex-wrap: wrap;
          justify-content: space-between;
          margin-top: 30px;
          font-size: 1em;
          color: #6c757d;
        }
        .color-scale-labels span {
          width: 9.09%;
          text-align: center;
          margin-bottom: 5px;
          color: white;
        }
      </style>
    </head>
    <body onload="loadTheme(); updateValues(); loadPowerState(); loadUnits();">
      <div class="dashboard fade-in">
        <h1>Ultrasonic Sensor Dashboard</h1>
        <button id="themeButton" class="toggle-button theme-toggle" onclick="toggleTheme()">Toggle Theme</button>
        <button id="powerButton" class="toggle-button power-toggle" onclick="togglePower()"></button>
        <button id="unitButton" class="toggle-button" onclick="toggleUnits()">Units (cm)</button>
        <div class="sensor-container">
          <div class="sensor-card">
            <i class="fas fa-ruler-vertical sensor-icon"></i>
            <div id="distanceValue" class="sensor-value">--</div>
            <span id="sensorUnit" class="sensor-unit">cm</span>
            <p id="distanceError" class="error-message"></p>
          </div>
        </div>
        <div class="color-scale">
          <div id="distanceArrow" class="color-scale-arrow"></div>
        </div>
        <div id="scaleLabels" class="color-scale-labels">
          <span>0</span><span>40</span><span>80</span><span>120</span><span>160</span><span>200</span><span>240</span><span>280</span><span>320</span><span>360</span><span>400</span>
        </div>
      </div>
      <script>
        let isFeet = false;
        function toggleTheme() {
          if(!getPower()){return;}
          let body = document.body;
          let theme = body.classList.contains('dark-mode') ? 'light-mode' : 'dark-mode';
          body.className = theme;
          localStorage.setItem('theme', theme);
        }
        function loadTheme() {
          let savedTheme = localStorage.getItem('theme') || 'light-mode';
          document.body.className = savedTheme;
        }
        function togglePower() {
          fetch('/powerToggle')
            .then(response => response.json())
            .then(data => {
              updatePowerDisplay(data.power);
              localStorage.setItem('powerState', data.power);
              updateBodyDim();
              updateButtons();
            });
        }
        function updatePowerDisplay(power) {
          let button = document.getElementById('powerButton');
          button.textContent = power ? 'ON' : 'OFF';
          button.className = power ? 'toggle-button power-toggle on' : 'toggle-button power-toggle off';
        }
        function loadPowerState() {
          let savedPower = localStorage.getItem('powerState');
          let power = savedPower === 'true' || savedPower === null ? true : false;
          updatePowerDisplay(power);
          updateBodyDim();
          updateButtons();
        }
        function updateBodyDim() {
          let savedPower = localStorage.getItem('powerState');
          let power = savedPower === 'true' || savedPower === null ? true : false;
          document.body.classList.toggle('dimmed', !power);
        }
        function updateValues() {
          setInterval(() => {
            fetch('/sensorData')
              .then(response => response.json())
              .then(data => {
                if (data.error) {
                  console.error(data.error);
                  document.getElementById('distanceValue').textContent = '--';
                  document.getElementById('distanceError').textContent = data.error;
                } else {
                  let displayVal = data.distance;
                  let displayUnit = 'cm';
                  if (data.useFeet) {
                    let feet = Math.floor(data.distance / 30.48);
                    let inches = ((data.distance / 30.48) - feet) * 12;
                    displayVal = feet + '\'' + inches.toFixed(1) + '"';
                    displayUnit = 'ft/in';
                  } else {
                    displayVal = data.distance.toFixed(2);
                  }
                  document.getElementById('distanceValue').textContent = displayVal;
                  document.getElementById('sensorUnit').textContent = displayUnit;
                  document.getElementById('distanceError').textContent = '';
                  updateDistanceArrow(data.distance, data.useFeet);
                }
              })
              .catch(error => {
                console.error('Error fetching data:', error);
                document.getElementById('distanceValue').textContent = '--';
                document.getElementById('distanceError').textContent = 'Network Error';
              });
          }, 2000);
        }
        function updateButtons(){
          let power = getPower();
          document.getElementById('themeButton').classList.toggle('disabled', !power);
        }
        function getPower(){
          let savedPower = localStorage.getItem('powerState');
          return savedPower === 'true' || savedPower === null ? true : false;
        }
        function updateDistanceArrow(dist, useFeet) {
          let maxDist = useFeet ? (14 * 30.48) : 400;
          let position = (dist / maxDist) * 100;
          position = Math.max(0, Math.min(position, 100));
          document.getElementById('distanceArrow').style.left = `calc(${position}% - 10px)`;
        }
        function toggleUnits() {
          fetch('/unitToggle')
            .then(response => response.json())
            .then(data => {
              isFeet = data.useFeet;
              updateUnitsDisplay(isFeet);
              localStorage.setItem('useFeet', isFeet);
              updateScaleLabels(isFeet);
            });
        }
        function updateUnitsDisplay(useFeet) {
          document.getElementById('unitButton').textContent = useFeet ? 'Units (ft/in)' : 'Units (cm)';
        }
        function loadUnits() {
          let savedUnits = localStorage.getItem('useFeet');
          isFeet = savedUnits === 'true';
          updateUnitsDisplay(isFeet);
          updateScaleLabels(isFeet);
        }
        function updateScaleLabels(useFeet) {
          let labels = useFeet ? ['0', '1', '2', '3', '4', '5', '6', '7', '8', '9', '10', '11'] : ['0', '40', '80', '120', '160', '200', '240', '280', '320', '360', '400'];
          let spans = document.getElementById('scaleLabels').getElementsByTagName('span');
          for (let i = 0; i < spans.length; i++) {
            spans[i].textContent = labels[i];
          }
        }
      </script>
    </body>
    </html>
  )rawliteral";
  server.send(200, "text/html; charset=utf-8", html);
}

void setup(void) {
  Serial.begin(115200);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  // Start in AP mode
  WiFi.softAP(apSSID, apPassword);
  Serial.println("ESP32 configured as Access Point");

  IPAddress myIP = WiFi.softAPIP();
  Serial.print("AP IP address: ");
  Serial.println(myIP);

  // Start mDNS
  if (!MDNS.begin("gatekeeper")) { // Use a hostname like "gatekeeper"
    Serial.println("Error setting up MDNS responder!");
    while (1) {
      delay(1000);
    }
  }
  Serial.println("mDNS responder started");
  MDNS.addService("http", "tcp", 80); // Advertise the HTTP service
  Serial.print("mDNS hostname: ");
  Serial.println("gatekeeper.local"); // Print the mDNS hostname

  server.on("/", handleRoot);
  server.on("/sensorData", handleSensorData);
  server.on("/powerToggle", handlePowerToggle);
  server.on("/unitToggle", handleUnitToggle);

  server.begin();
  Serial.println("HTTP server started");
}

void loop(void) {
  server.handleClient();
  delay(2);
}
