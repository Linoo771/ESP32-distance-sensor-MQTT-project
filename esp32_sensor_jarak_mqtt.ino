// ESP32 + Sensor Jarak Ultrasonik HC-SR04 + MQTT - Simulasi Wokwi
#include <WiFi.h>
#include <PubSubClient.h>

const char* ssid = "Wokwi-GUEST";
const char* password = "";
const char* mqtt_server = "broker.hivemq.com";
const char* mqtt_topic = "praktikum/iot-jarak";

WiFiClient espClient;
PubSubClient client(espClient);

void reconnect() {
  while (!client.connected()) {
    // Client ID dibuat unik supaya tidak tabrakan di broker publik
    String clientId = "ESP32Jarak-" + String((uint32_t)ESP.getEfuseMac(), HEX);
    if (client.connect(clientId.c_str())) {
      Serial.println("MQTT terhubung");
    } else {
      Serial.print("MQTT gagal, kode=");
      Serial.print(client.state());
      Serial.println(", coba lagi 2 detik");
      delay(2000);
    }
  }
}

void hubungkanWiFi() {
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) { delay(500); Serial.print("."); }
  Serial.println("\nWiFi terhubung");
}

const int pinTrig = 5;
const int pinEcho = 18;

void setup() {
  Serial.begin(115200);
  pinMode(pinTrig, OUTPUT);
  pinMode(pinEcho, INPUT);
  hubungkanWiFi();
  client.setServer(mqtt_server, 1883);
}

void loop() {
  if (!client.connected()) reconnect();
  client.loop();

  digitalWrite(pinTrig, LOW);
  delayMicroseconds(2);
  digitalWrite(pinTrig, HIGH);
  delayMicroseconds(10);
  digitalWrite(pinTrig, LOW);

  long durasi = pulseIn(pinEcho, HIGH, 30000);
  float jarak = durasi * 0.034 / 2;
  const char* status = (durasi == 0) ? "Tidak terdeteksi" :
                       (jarak < 20) ? "Dekat" : (jarak < 100) ? "Sedang" : "Jauh";

  char payload[128];
  snprintf(payload, sizeof(payload),
    "{\"jarak_cm\":%.1f,\"status\":\"%s\"}", jarak, status);

  client.publish(mqtt_topic, payload);
  Serial.println(payload);
  delay(2000);
}
