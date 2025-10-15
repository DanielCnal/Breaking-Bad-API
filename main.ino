#include <WiFi.h>
#include <WiFiClient.h>
#include <ArduinoJson.h>

// WiFi credentials
const char* ssid = "your_ssid";
const char* password = "your_password";

// Server
WiFiServer server(80);

// JSON data
const char* jsonData = R"([
  {"char_id": 11, "name": "Domingo Molina", "img": "https://bogdanflorea.ro/images/breaking-bad/domingo-molina-11.png"},
  {"char_id": 23, "name": "Andrea Cantillo", "img": "https://bogdanflorea.ro/images/breaking-bad/andrea-cantillo-23.png"},
  {"char_id": 53, "name": "Pamela", "img": "https://bogdanflorea.ro/images/breaking-bad/pamela-53.png"},
  {"char_id": 40, "name": "George Merkert", "img": "https://bogdanflorea.ro/images/breaking-bad/george-merkert-40.png"},
  {"char_id": 36, "name": "Wendy S.", "img": "https://bogdanflorea.ro/images/breaking-bad/wendy-s-36.png"},
  {"char_id": 31, "name": "Adam Pinkman", "img": "https://bogdanflorea.ro/images/breaking-bad/adam-pinkman-31.png"},
  {"char_id": 43, "name": "SAC Ramey", "img": "https://bogdanflorea.ro/images/breaking-bad/sac-ramey-43.png"},
  {"char_id": 48, "name": "Tortuga", "img": "https://bogdanflorea.ro/images/breaking-bad/tortuga-48.png"},
  {"char_id": 25, "name": "Carmen Molina", "img": "https://bogdanflorea.ro/images/breaking-bad/carmen-molina-25.png"},
  {"char_id": 52, "name": "Kaylee Ehrmantraut", "img": "https://bogdanflorea.ro/images/breaking-bad/kaylee-ehrmantraut-52.png"},
  {"char_id": 35, "name": "Dr. Delcavoli", "img": "https://bogdanflorea.ro/images/breaking-bad/dr-delcavoli-35.png"},
  {"char_id": 16, "name": "Jane Margolis", "img": "https://bogdanflorea.ro/images/breaking-bad/jane-margolis-16.png"},
  {"char_id": 57, "name": "Jack Welker", "img": "https://bogdanflorea.ro/images/breaking-bad/jack-welker-57.png"},
  {"char_id": 9, "name": "Gustavo Fring", "img": "https://bogdanflorea.ro/images/breaking-bad/gustavo-fring-9.png"},
  {"char_id": 44, "name": "Victor", "img": "https://bogdanflorea.ro/images/breaking-bad/victor-44.png"},
  {"char_id": 34, "name": "Emilio Koyama", "img": "https://bogdanflorea.ro/images/breaking-bad/emilio-koyama-34.png"},
  {"char_id": 20, "name": "Steven Gomez", "img": "https://bogdanflorea.ro/images/breaking-bad/steven-gomez-20.png"},
  {"char_id": 7, "name": "Mike Ehrmantraut", "img": "https://bogdanflorea.ro/images/breaking-bad/mike-ehrmantraut-7.png"},
  {"char_id": 55, "name": "Stacey Ehrmantraut", "img": "https://bogdanflorea.ro/images/breaking-bad/stacey-ehrmantraut-55.png"},
  {"char_id": 1, "name": "Walter White", "img": "https://bogdanflorea.ro/images/breaking-bad/walter-white-1.png"}
])";

bool networkConfigSkipped = false; // Set this based on app input

void applyPenalty() {
  Serial.println("Penalty applied: network configuration skipped.");
  // Add penalty logic here
}

void scanWiFiNetworks() {
  Serial.println("Scanning for WiFi networks...");

  int n = WiFi.scanNetworks();
  if (n == 0) {
    Serial.println("No networks found");
  } else {
    Serial.println("Networks found:");
    for (int i = 0; i < n; ++i) {
      Serial.printf("%d: %s (%d)\n", i + 1, WiFi.SSID(i).c_str(), WiFi.RSSI(i));
    }
  }
}

void connectToWiFi(const char* ssid, const char* password) {
  Serial.print("Connecting to ");
  Serial.println(ssid);

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("WiFi connected.");
  Serial.println("IP address: ");
  Serial.println(WiFi.localIP());
}

void handleClientRequest(WiFiClient client) {
  String request = client.readStringUntil('\r');
  Serial.println("Request: " + request);
  client.flush();

  if (request.indexOf("/data") != -1) {
    // Send the JSON data to the client
    client.println(jsonData);
  } else if (request.indexOf("/details?char_id=") != -1) {
    // Extract char_id from request
    int charIdStart = request.indexOf('=') + 1;
    int charIdEnd = request.indexOf(' ', charIdStart);
    String charIdStr = request.substring(charIdStart, charIdEnd);
    int charId = charIdStr.toInt();

    // Parse JSON and find the requested entry
    DynamicJsonDocument doc(4096);
    deserializeJson(doc, jsonData);
    JsonArray array = doc.as<JsonArray>();
    for (JsonObject entry : array) {
      if (entry["char_id"] == charId) {
        String response;
        serializeJson(entry, response);
        client.println(response);
        break;
      }
    }
  } else {
    client.println("Invalid request");
  }
}

void setup() {
  Serial.begin(115200);

  // Start WiFi in station mode
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  delay(100);

  Serial.println("Setup done");

  if (networkConfigSkipped) {
    applyPenalty();
  } else {
    scanWiFiNetworks();
    // Connect to WiFi
    connectToWiFi(ssid, password);
  }

  // Start the server
  server.begin();
}

void loop() {
  WiFiClient client = server.available();
  if (client) {
    Serial.println("New client connected");
    handleClientRequest(client);
    delay(10);
    client.stop();
    Serial.println("Client disconnected");
  }
}