#include <WiFi.h>
#include <ESP32WebServer.h>

// Déclaration des broches pour contrôler les moteurs
int IN1 = 15;  // Broche D15 de l'ESP32
int IN2 = 2;   // Broche D2 de l'ESP32
int IN3 = 19;  // Broche D19 de l'ESP32
int IN4 = 21;  // Broche D21 de l'ESP32

// Création du serveur web sur le port 80
ESP32WebServer server(80);

// Fonctions de contrôle des moteurs
void forward() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void backward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void turnLeft() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

void turnRight() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, HIGH);
}

void stopMotor() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

void handleRoot() {
  String html = "<h1>Control the Car</h1>";
  html += "<button onclick=\"location.href='/forward'\">Forward</button><br>";
  html += "<button onclick=\"location.href='/backward'\">Backward</button><br>";
  html += "<button onclick=\"location.href='/turnLeft'\">Turn Left</button><br>";
  html += "<button onclick=\"location.href='/turnRight'\">Turn Right</button><br>";
  html += "<button onclick=\"location.href='/stop'\">Stop</button><br>";
  server.send(200, "text/html", html);
}


void setup() {
  // Initialisation des broches de contrôle des moteurs
  Serial.begin(9600);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); 
  pinMode(IN4, OUTPUT);

  // Connexion au WiFi
  WiFi.begin("Aina Kevin", "randriamaholison");
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Connexion au WiFi...");
  }
  Serial.println("Connecté au WiFi");
  Serial.println(WiFi.localIP());

  // Définition des routes du serveur web
  server.on("/", HTTP_GET, handleRoot);
  server.on("/forward", HTTP_GET, forward);
  server.on("/backward", HTTP_GET, backward);
  server.on("/turnLeft", HTTP_GET, turnLeft);
  server.on("/turnRight", HTTP_GET, turnRight);
  server.on("/stop", HTTP_GET, stopMotor);

  // Lancer le serveur
  server.begin();
}

void loop() {
  server.handleClient();
}
