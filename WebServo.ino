#include <ESPAsyncWebServer.h>
#include <ESP32Servo.h>

const char* ssid = "TEACHERS";
const char* password = "OiBoi2013?";

AsyncWebServer server(80);

Servo servo1;
Servo servo2;
Servo servo3;
Servo servo4;
Servo servo5;

const int servo1Pin = 25; // GPIO25
const int servo2Pin = 26; // GPIO26
const int servo3Pin = 27; // GPIO27
const int servo4Pin = 14; // GPIO14
const int servo5Pin = 12; // GPIO12

bool cyclicMovement = false;

int servo1Angle = 0;
int servo2Angle = 0;
int servo3Angle = 0;
int servo4Angle = 0;
int servo5Angle = 0;

int target1Angle = 0;
int target2Angle = 0;
int target3Angle = 0;
int target4Angle = 0;
int target5Angle = 0;

void setup() {
  Serial.begin(115200);

  // Connect to Wi-Fi
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Connecting to WiFi...");
  }
  Serial.println("Connected to WiFi");
  Serial.println(WiFi.localIP());

  // Attach servos
  servo1.attach(servo1Pin);
  servo2.attach(servo2Pin);
  servo3.attach(servo3Pin);
  servo4.attach(servo4Pin);
  servo5.attach(servo5Pin);

  // Route for root
  server.on("/", HTTP_GET, [](AsyncWebServerRequest *request){
    request->send(200, "text/html", R"rawliteral(
      <html>
      <head>
        <title>Servo Control</title>
      </head>
      <body>
        <h1>Servo Control</h1>
        <p>Servo 1: <input type='range' min='0' max='180' id='servo1Slider' value='0' onchange='updateServo(1)'></p>
        <p>Servo 2: <input type='range' min='0' max='180' id='servo2Slider' value='0' onchange='updateServo(2)'></p>
        <p>Servo 3: <input type='range' min='0' max='180' id='servo3Slider' value='0' onchange='updateServo(3)'></p>
        <p>Servo 4: <input type='range' min='0' max='180' id='servo4Slider' value='0' onchange='updateServo(4)'></p>
        <p>Servo 5: <input type='range' min='0' max='180' id='servo5Slider' value='0' onchange='updateServo(5)'></p>
        <p><button onclick='toggleCyclicMovement()'>Toggle Cyclic Movement</button></p>
        <script>
          function updateServo(id) {
            var sliderValue = document.getElementById('servo' + id + 'Slider').value;
            var xhr = new XMLHttpRequest();
            xhr.open('GET', '/servo?id=' + id + '&value=' + sliderValue, true);
            xhr.send();
          }

          function toggleCyclicMovement() {
            var xhr = new XMLHttpRequest();
            xhr.open('GET', '/toggleCyclic', true);
            xhr.send();
          }
        </script>
      </body>
      </html>
    )rawliteral");
  });

  // Route to handle servo updates
  server.on("/servo", HTTP_GET, [](AsyncWebServerRequest *request) {
    if (request->hasArg("id") && request->hasArg("value")) {
      int id = request->arg("id").toInt();
      int value = request->arg("value").toInt();
      switch (id) {
        case 1:
          target1Angle = value;
          break;
        case 2:
          target2Angle = value;
          break;
        case 3:
          target3Angle = value;
          break;
        case 4:
          target4Angle = value;
          break;
        case 5:
          target5Angle = value;
          break;
        default:
          break;
      }
      request->send(200, "text/plain", "OK");
    } else {
      request->send(400, "text/plain", "Missing parameters");
    }
  });

  // Route to toggle cyclic movement
  server.on("/toggleCyclic", HTTP_GET, [](AsyncWebServerRequest *request) {
    cyclicMovement = !cyclicMovement;
    request->send(200, "text/plain", cyclicMovement ? "Cyclic Movement Enabled" : "Cyclic Movement Disabled");
  });

  // Start server
  server.begin();
}

void loop() {
  static int step1 = 1, step2 = 1, step3 = 1, step4 = 1, step5 = 1;
  if (cyclicMovement) {
    servo1Angle += step1;
    if (servo1Angle >= target1Angle || servo1Angle <= 0) step1 = -step1;
    servo1.write(servo1Angle);

    servo2Angle += step2;
    if (servo2Angle >= target2Angle || servo2Angle <= 0) step2 = -step2;
    servo2.write(servo2Angle);

    servo3Angle += step3;
    if (servo3Angle >= target3Angle || servo3Angle <= 0) step3 = -step3;
    servo3.write(servo3Angle);

    servo4Angle += step4;
    if (servo4Angle >= target4Angle || servo4Angle <= 0) step4 = -step4;
    servo4.write(servo4Angle);

    servo5Angle += step5;
    if (servo5Angle >= target5Angle || servo5Angle <= 0) step5 = -step5;
    servo5.write(servo5Angle);

    delay(15);
  }
}
