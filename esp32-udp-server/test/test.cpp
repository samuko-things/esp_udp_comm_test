#include <Arduino.h>
#include "data_processing.h"


void setup() {
  Serial.begin(115200);
}

void loop() {
  delay(2000);

  // === Encode
  float original = -1 * (float)random(100000, 100000000) / 10000.0;
  floatToByte(original, buffer);
  float reconstructed = byteToFloat(buffer);

  Serial.println("=== Transfer Test ===");
  Serial.print("Original: ");
  Serial.println(original, 10);
  Serial.print("Reconstructed: ");
  Serial.println(reconstructed, 10);

  Serial.println();
}
