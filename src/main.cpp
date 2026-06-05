#include <Arduino.h>
#include <EspNowHelper.h>
#include <WebServer.h>
#include <WiFi.h>
#include <esp_now.h>
#include <shared_hardware_config.h>

#include "hardware_config.h"
#include "web_page.h"

EspNowHelper espNow;
WebServer server(80);

uint8_t hubMac[] = HUB_MAC_ADDRESS;

static volatile bool espNowSendDone = false;
static volatile bool espNowSendOk = false;

void onEspNowSent(const uint8_t* mac, esp_now_send_status_t status) {
  espNowSendOk = (status == ESP_NOW_SEND_SUCCESS);
  espNowSendDone = true;
}

void handleRoot() {
  server.send_P(200, "text/html", INDEX_HTML);
}

void handleCalibrate() {
  if (!server.hasArg("id")) {
    server.send(400, "application/json", "{\"error\":\"missing id\"}");
    return;
  }
  int deviceId = server.arg("id").toInt();
  bool isCalibrated = server.hasArg("state") && server.arg("state") == "1";

  espNowSendDone = false;
  espNowSendOk = false;
  espNow.sendModuleOverride(hubMac, deviceId, isCalibrated);

  // Wait up to 1500ms for the ESP-NOW send callback
  unsigned long start = millis();
  while (!espNowSendDone && millis() - start < 1500) {
    delay(10);
  }

  if (!espNowSendDone) {
    Serial.printf("Calibrate timeout for device %d\n", deviceId);
    server.send(200, "application/json", "{\"ok\":false,\"error\":\"timeout\"}");
  } else if (!espNowSendOk) {
    Serial.printf("Calibrate delivery failed for device %d\n", deviceId);
    server.send(200, "application/json", "{\"ok\":false,\"error\":\"delivery failed\"}");
  } else {
    Serial.printf("Calibrate %s for device %d\n", isCalibrated ? "ON" : "OFF", deviceId);
    server.send(200, "application/json", "{\"ok\":true}");
  }
}

void handleTravel() {
  espNowSendDone = false;
  espNowSendOk = false;
  espNow.sendTravelOverride(hubMac, DEVICE_ID);

  unsigned long start = millis();
  while (!espNowSendDone && millis() - start < 1500) {
    delay(10);
  }

  if (!espNowSendDone) {
    Serial.println("Travel override timeout");
    server.send(200, "application/json", "{\"ok\":false,\"error\":\"timeout\"}");
  } else if (!espNowSendOk) {
    Serial.println("Travel override delivery failed");
    server.send(200, "application/json", "{\"ok\":false,\"error\":\"delivery failed\"}");
  } else {
    Serial.println("Travel override sent");
    server.send(200, "application/json", "{\"ok\":true}");
  }
}

void handleReset() {
  espNowSendDone = false;
  espNowSendOk = false;
  espNow.sendResetOverride(hubMac, DEVICE_ID);

  unsigned long start = millis();
  while (!espNowSendDone && millis() - start < 1500) {
    delay(10);
  }

  if (!espNowSendDone) {
    Serial.println("Reset override timeout");
    server.send(200, "application/json", "{\"ok\":false,\"error\":\"timeout\"}");
  } else if (!espNowSendOk) {
    Serial.println("Reset override delivery failed");
    server.send(200, "application/json", "{\"ok\":false,\"error\":\"delivery failed\"}");
  } else {
    Serial.println("Reset override sent");
    server.send(200, "application/json", "{\"ok\":true}");
  }
}

void setup() {
  Serial.begin(115200);

  // Connect to home WiFi network.
  // IMPORTANT: The router's 2.4GHz channel must be set to 1 so that this
  // device's radio (locked to the AP's channel) matches the HUB's ESP-NOW
  // channel (channel 1 default when not connected to a router).
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.printf("Connected! IP: %s  channel: %d\n", WiFi.localIP().toString().c_str(),
                WiFi.channel());

  // Initialize ESP-NOW and register the HUB as a peer
  espNow.begin(DEVICE_ID);
  esp_now_register_send_cb(onEspNowSent);
  espNow.addPeer(hubMac);

  // Web server routes
  server.on("/", handleRoot);
  server.on("/calibrate", handleCalibrate);
  server.on("/travel", handleTravel);
  server.on("/reset", handleReset);
  server.begin();
  Serial.println("Web server started");
}

void loop() {
  server.handleClient();
}