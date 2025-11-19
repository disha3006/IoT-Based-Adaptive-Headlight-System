#include <esp_now.h>
#include <WiFi.h>

#define POT_PIN 34  // Analog input pin
#define MIN_ANGLE -100  // Customize this as needed
#define MAX_ANGLE 100

// MAC address of RX ESP
uint8_t rxMacAddress[] = {0x5c, 0x01, 0x3b, 0x4e, 0x11, 0xe8};

typedef struct struct_message {
  int steering_angle; // value from -45 (left) to +45 (right)
} struct_message;

struct_message txData;

void onSent(const uint8_t *mac_addr, esp_now_send_status_t status) {
  Serial.print("Send status: ");
  Serial.println(status == ESP_NOW_SEND_SUCCESS ? "Success" : "Fail");
}

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();

  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }

  esp_now_register_send_cb(onSent);

  esp_now_peer_info_t peerInfo = {};
  memcpy(peerInfo.peer_addr, rxMacAddress, 6);
  peerInfo.channel = 0;
  peerInfo.encrypt = false;

  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    Serial.println("Failed to add peer");
    return;
  }

  pinMode(POT_PIN, INPUT);
}

void loop() {
  int potValue = analogRead(POT_PIN);  // 0 - 4095
  int angle = map(potValue, 0, 4095, MIN_ANGLE, MAX_ANGLE);

  txData.steering_angle = angle;
  esp_now_send(rxMacAddress, (uint8_t *)&txData, sizeof(txData));

  delay(100);  // adjust for smoothness
}
