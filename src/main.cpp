#include <Arduino.h>
#include <WiFi.h>
#include <ESP32Ping.h>
#include "secrets.h"


void connectWifi(){
  Serial.print("Connecting to WiFi");
  WiFi.begin(WiFi_ssid, WiFi_password);

  while (WiFi.status() != WL_CONNECTED){
    delay(500);
    Serial.print(".");
  }
  Serial.println("");
  Serial.println("WiFi connected");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());
}

void pingGoogle(){
  Serial.println("Pinging google.com .....");

  bool success = Ping.ping("google.com");

  if(success){
    Serial.println("Ping successful");
    Serial.print("Average time (ms): ");
    Serial.println(Ping.averageTime());
  } else {
    Serial.println("Ping failed");
  }
}

#define LED_BUILTIN 2


void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  connectWifi();
  pingGoogle();
  pinMode(LED_BUILTIN, OUTPUT);

}

void loop() {
  
  Serial.println("Wait for 10s delay...");
  delay(10000);
  pingGoogle();
  digitalWrite(LED_BUILTIN, HIGH);
  delay(1000);
  digitalWrite(LED_BUILTIN, LOW);
  delay(1000);

}