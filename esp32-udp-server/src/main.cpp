#include <Arduino.h>
#include <WiFi.h>
#include "udp_comm.h"

//set up to connect to an existing network (e.g. mobile hotspot from laptop that will run the python code)
const char* ssid = "samukospot";
const char* password = "samuko312";
int counter = 0;


unsigned long wifiConnectTime, wifiConnectTimeInterval=500;
unsigned long sensorUpdateTime, sensorUpdateTimeInterval=50;
unsigned long udpLoopTime, udpLoopTimeInterval=5;

void setup()
{
  Serial.begin(115200);

  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, LOW);

  WiFi.begin(ssid, password);

  // Wait for connection
  while (WiFi.status() != WL_CONNECTED)
  {
    digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
    delay(500);
    Serial.print(".");
  }

  digitalWrite(LED_BUILTIN, LOW);

  Serial.println("Connected to wifi");
  Udp.begin(localUdpPort);
  Serial.printf("Now listening at IP %s, UDP port %d\n", WiFi.localIP().toString().c_str(), localUdpPort);

  udpLoopTime = millis();
  sensorUpdateTime = millis();
  wifiConnectTime = millis();
}

void loop()
{  
  if ((WiFi.status() != WL_CONNECTED) && ((millis() - wifiConnectTime) >= wifiConnectTimeInterval))
  {
    Serial.println("Reconnecting to WiFi...");
    digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
    WiFi.disconnect();
    WiFi.reconnect();
 
    wifiConnectTime = millis();
  }

  if ((millis() - sensorUpdateTime) >= sensorUpdateTimeInterval)
  {
    // Serial.println("Reading Sensors");
    sensorA = -1 * (float)random(10000, 10000000) / 100.0;
    sensorB = -1 * (float)random(10000, 10000000) / 100.0;
    sensorC = -1 * (float)random(10000, 10000000) / 100.0;

    sensorUpdateTime = millis();
  }
  
  if ((millis() - udpLoopTime) >= udpLoopTimeInterval)
  {
    recieve_and_send_data();
    udpLoopTime = millis();
  }
  
}