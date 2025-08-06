#ifndef UDP_COMM_H
#define UDP_COMM_H

#include <WiFiUdp.h>
#include "command_functions.h"

WiFiUDP Udp;
unsigned int localUdpPort = 4210;  //  port to listen on
char incomingPacket[256];  // buffer for incoming packets

String dataMsg = "", dataMsgBuffer, dataMsgBufferArray[3];
String sendMsg = "";

void send_data_udp(String msg){
  Udp.beginPacket(Udp.remoteIP(), Udp.remotePort());
  Udp.printf(msg.c_str());
  Udp.endPacket();
}

void recieve_and_send_data(){
  // Serial.println("working");
  int packetSize = Udp.parsePacket();
  if (packetSize)
  {
    // receive incoming UDP packets
    // Serial.printf("Received %d bytes from %s, port %d\n", packetSize, Udp.remoteIP().toString().c_str(), Udp.remotePort());
    int len = Udp.read(incomingPacket, 255);
      if (len > 0)
      {
        incomingPacket[len] = 0;
      }

    // Serial.printf("UDP packet contents: %s\n", incomingPacket);

    dataMsg = String(incomingPacket);
    // Serial.println(dataMsg);
    dataMsg.trim();

    int indexPos = 0, i = 0;

    if (dataMsg != "")
    {
      do
      {
        indexPos = dataMsg.indexOf(',');
        if (indexPos != -1)
        {
          dataMsgBuffer = dataMsg.substring(0, indexPos);
          dataMsg = dataMsg.substring(indexPos + 1, dataMsg.length());
          dataMsgBufferArray[i] = dataMsgBuffer;
          dataMsgBuffer = "";
        }
        else
        {
          if (dataMsg.length() > 0)
            dataMsgBufferArray[i] = dataMsg;
        }
        i += 1;
      } while (indexPos >= 0);
    }

    // Serial.println(dataMsgBufferArray[0]);
    // Serial.println(dataMsgBufferArray[1]);

    if (dataMsgBufferArray[0] != "")
    {
      digitalWrite(LED_BUILTIN, HIGH);

      if (dataMsgBufferArray[0] == "/led")
      {
        sendMsg = commandLed(dataMsgBufferArray[1].toInt());
        send_data_udp(sendMsg);
      }

      else if (dataMsgBufferArray[0] == "/sensor")
      {
        sendMsg = readSensorData(dataMsgBufferArray[0]);
        send_data_udp(sendMsg);
      }

      digitalWrite(LED_BUILTIN, LOW);
    }
    else
    {
      digitalWrite(LED_BUILTIN, HIGH);

      sendMsg = "0";
      send_data_udp(sendMsg);

      digitalWrite(LED_BUILTIN, LOW);
    }

    sendMsg = "";
    dataMsg = "";
    dataMsgBuffer = "";
    dataMsgBufferArray[0] = "";
    dataMsgBufferArray[1] = "";
    dataMsgBufferArray[2] = "";
  } 
}

#endif