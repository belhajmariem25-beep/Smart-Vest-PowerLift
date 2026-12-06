
#include <WiFi.h>
#include <PubSubClient.h>
#include <DHTesp.h>

// Broches des capteurs
#define DHT_PIN 15
#define BPM_PIN 34
#define BALANCE_PIN 35

// Broches des actionneurs
#define LED_GREEN 19
#define LED_RED 21
#define BUZZER_PIN 18

// Seuils de demonstration
#define BPM_MAX 140
#define TEMP_MAX 35
#define TEMP_MIN 10
#define BALANCE_MAX 20

WiFiClient espClient;
PubSubClient client(espClient);
DHTesp dht;

bool sensorReady = false;

void setup() {
  Serial.begin(115200);

  Serial.println("SMART VEST POWERLIFT V2");

  WiFi.mode(WIFI_STA);
  WiFi.scanNetworks();
  WiFi.begin("Wokwi-GUEST", "", 6);

  client.setServer("broker.hivemq.com", 1883);
}

void loop() {

  // Connexion Wi-Fi
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("Connexion Wi-Fi...");
    delay(2000);
    return;
  }

  // Connexion MQTT
  if (!client.connected()) {
    String id = "PowerLift-" + String(esp_random(), HEX);

    if (!client.connect(id.c_str())) {
      Serial.print("Erreur MQTT : ");
      Serial.println(client.state());
      delay(2000);
      return;
    }

    Serial.println("MQTT CONNECTE");
  }

  client.loop();

  // Initialisation des composants
  if (!sensorReady) {

    dht.setup(DHT_PIN, DHTesp::DHT22);

    pinMode(BPM_PIN, INPUT);
    pinMode(BALANCE_PIN, INPUT);

    pinMode(LED_GREEN, OUTPUT);
    pinMode(LED_RED, OUTPUT);
    pinMode(BUZZER_PIN, OUTPUT);

    digitalWrite(LED_GREEN, LOW);
    digitalWrite(LED_RED, LOW);
    digitalWrite(BUZZER_PIN, LOW);

    analogReadResolution(12);

    sensorReady = true;
    delay(2000);
  }

  // Acquisition des donnees
  TempAndHumidity data = dht.getTempAndHumidity();

  int bpm = map(
    analogRead(BPM_PIN), 0, 4095, 50, 180
  );

  int balance = map(
    analogRead(BALANCE_PIN), 0, 4095, 0, 100
  );

  // Detection des anomalies
  bool sensorError = isnan(data.temperature) ||
                     isnan(data.humidity);

  bool alerteBPM = bpm > BPM_MAX;

  bool alerteTemp = data.temperature > TEMP_MAX ||
                    data.temperature < TEMP_MIN;

  bool alerteBalance = balance > BALANCE_MAX;

  bool alerte = sensorError ||
                alerteBPM ||
                alerteTemp ||
                alerteBalance;

  // Commande des LED et du buzzer
  if (alerte) {
    digitalWrite(LED_GREEN, LOW);
    digitalWrite(LED_RED, HIGH);
    tone(BUZZER_PIN, 1000);
  } else {
    digitalWrite(LED_GREEN, HIGH);
    digitalWrite(LED_RED, LOW);
    noTone(BUZZER_PIN);
  }

  // Affichage des resultats
  Serial.println("==========================");
  Serial.println("SMART VEST POWERLIFT");
  Serial.println("WIFI CONNECTE");

  Serial.print("BPM simule : ");
  Serial.println(bpm);

  Serial.print("Temperature : ");
  Serial.print(data.temperature);
  Serial.println(" C");

  Serial.print("Humidite : ");
  Serial.print(data.humidity);
  Serial.println(" %");

  Serial.print("Desequilibre : ");
  Serial.print(balance);
  Serial.println(" %");

  Serial.print("ETAT : ");
  Serial.println(alerte ? "ALERTE" : "NORMAL");

  // Identification des anomalies
  if (sensorError)
    Serial.println("CAUSE : Erreur capteur DHT22");

  if (alerteBPM)
    Serial.println("CAUSE : Frequence cardiaque elevee");

  if (alerteTemp)
    Serial.println("CAUSE : Temperature anormale");

  if (alerteBalance)
    Serial.println("CAUSE : Desequilibre postural");

  // Construction du message JSON
  String payload = "{\"bpm_simule\":";
  payload += String(bpm);

  payload += ",\"temperature\":";
  payload += isnan(data.temperature) ?
             "null" : String(data.temperature);

  payload += ",\"humidite\":";
  payload += isnan(data.humidity) ?
             "null" : String(data.humidity);

  payload += ",\"desequilibre\":";
  payload += String(balance);

  payload += ",\"alerte\":";
  payload += alerte ? "true" : "false";

  payload += "}";

  // Publication MQTT
  if (client.publish(
      "demo/smartvest/powerlift/2026/telemetry",
      payload.c_str())) {
    Serial.println("MQTT : PUBLICATION OK");
  } else {
    Serial.println("MQTT : ECHEC PUBLICATION");
  }

  Serial.print("JSON : ");
  Serial.println(payload);

  delay(2000);
}
