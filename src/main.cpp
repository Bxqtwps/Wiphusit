#include <WiFi.h>
#include <PubSubClient.h>

// WiFi
const char* ssid = "B.";
const char* password = "0631904345";

// MQTT Broker
const char* mqtt_server = "172.20.10.10";  // เปลี่ยนเป็น IP ของเครื่องที่รัน Mosquitto

WiFiClient espClient;
PubSubClient client(espClient);

void connectToWiFi() {
  Serial.print("Connecting to WiFi...");
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println(" connected.");
}

void reconnectMQTT() {
  while (!client.connected()) {
    Serial.print("Connecting to MQTT...");
    if (client.connect("ESP32Client")) {
      Serial.println(" connected.");
    } else {
      Serial.print(" failed, rc=");
      Serial.print(client.state());
      Serial.println(" trying again in 5 seconds.");
      delay(5000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  connectToWiFi();
  client.setServer(mqtt_server, 1883);
}

void loop() {
  if (!client.connected()) {
    reconnectMQTT();
  }
  client.loop();

  // สุ่มค่า
  int value1 = random(0, 101);
  int value2 = random(0, 101);

  // สร้าง JSON string
  String payload = "{\"value1\":" + String(value1) + ",\"value2\":" + String(value2) + "}";
  Serial.println("Publishing: " + payload);

  client.publish("esp32/data", payload.c_str());

  delay(5000);  // ทุก 5 วินาที
}
