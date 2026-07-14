#include <ESP32Servo.h>
#include <WiFi.h>
#include <WebServer.h>

// nombre y contraseña wifi de la esp
#define WIFI_SSID     "Wifitest"
#define WIFI_PASSWORD "12345678"

//pines del brushless y el servo
#define PIN_ESC       32
#define PIN_SERV      33

Servo esc;
Servo servo;
WebServer server(80);

// ---------- ESC ----------
// Valor web 
int escweb = 0;

// ---------- SERVO ----------
// Valor web 
int servoweb = 90;

// HTML web 
const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
    <meta name="viewport" content="width=device-width, initial-scale=1">
    <title>Control Brushless y Servo</title>
    <style>
        body {
            font-family: Arial;
            text-align: center;
            margin: 0;
            padding: 20px;
        }
        h2 { margin-bottom: 20px; }
        .value { font-weight: bold; font-size: 1.3em; }

        .control-block {
            margin: 25px auto;
            max-width: 500px;
        }
        .slider {
            width: 90%;
            height: 40px;
        }
    </style>
    <script>
        function updateESC(value) {
            document.getElementById("escweb").innerText = value;
            fetch("/set?device=esc&val=" + value);
        }
        function updateServo(value) {
            document.getElementById("servoweb").innerText = value;
            fetch("/set?device=servo&val=" + value);
        }
    </script>
</head>
<body>
    <h2>Control Brushless y Servo</h2>

    <div class="control-block">
        <h3>Brushless</h3>
        <input type="range" min="0" max="180" value="0" class="slider"
               oninput="updateESC(this.value)">
        <div>Valor: <span id="escweb" class="value">0</span></div>
    </div>

    <div class="control-block">
        <h3>Servo</h3>
        <input type="range" min="45" max="135" value="90" class="slider"
               oninput="updateServo(this.value)">
        <div>Valor: <span id="servoweb" class="value">90</span></div>
    </div>

</body>
</html>
)rawliteral";

void handleRoot() {
    server.send(200, "text/html", index_html);
}

void handleNotFound() {
    server.send(404, "text/plain", "Not found");
}

void handleSet() {
    String device = server.arg("device");//servo o esc
    String valStr = server.arg("val"); 

    if (valStr.length() == 0) {
        server.send(400, "text/plain", "Missing 'val' parameter");
        return;
    }
    
    int newValue = valStr.toInt();
    
    if (device == "esc") {
        // Guarda valor ESC.
        escweb = constrain(newValue, 0, 180);
        server.send(200, "text/plain", "OK");
    }
    else if (device == "servo") {
        // Valor server servo
        servoweb = constrain(newValue, 45, 135);
        server.send(200, "text/plain", "OK");
    }
    else {
        server.send(400, "text/plain", "Invalid device. Use 'esc' or 'servo'");
    }
}


void setup() {
    Serial.begin(115200); 

    esc.attach(PIN_ESC, 1000, 2000); // ancho d pulso minimo y máximo
    servo.attach(PIN_SERV);
    
    esc.write(escweb);
    servo.write(servoweb);

    //-------SETUP WIFI---------
    WiFi.mode(WIFI_AP);
    WiFi.softAP(WIFI_SSID, WIFI_PASSWORD);//crea su propia red wifi

    IPAddress apIP = WiFi.softAPIP(); // Asigna la IP

    server.on("/", handleRoot);//envia el HTML si ordenador realiza la peticion a la IP
    server.on("/set", handleSet);//lee los parametros de los sliders y los guarda en variables
    server.onNotFound(handleNotFound);

    server.begin();
    Serial.println("Webserver started");
}

void loop() {
    //imprime la IP 
    //Serial.print("IP address: ");
    //Serial.println(WiFi.softAPIP()); // imprime la IP donde se publica el html
    server.handleClient();//check si hay unapeticion http de alguien conectado
    
    //ESC y servo 

    esc.write(escweb); // envia los datos al esc
    servo.write(servoweb); // envia los datos al servo


}
