#ifndef DATA_PROCESSING_H
#define DATA_PROCESSING_H

#include <Arduino.h>
#include <stdint.h>

struct FloatParts {
  int32_t integerPart;
  int32_t fractionalPart;
};

FloatParts parts;
uint8_t buffer[8];

void floatToParts(float value, FloatParts &out) {
  out.integerPart = (int32_t)value;
  out.fractionalPart = (int32_t)((value - out.integerPart) * 10000000000);
}

float combineParts(const FloatParts &data) {
  return data.integerPart + (data.fractionalPart / 10000000000.0);
}

void structToBytes(const FloatParts &data, uint8_t *outBuffer) {
  memcpy(outBuffer, &data, sizeof(FloatParts));
}

void bytesToStruct(const uint8_t *inBuffer, FloatParts &out) {
  memcpy(&out, inBuffer, sizeof(FloatParts));
}

//---------------------------------------------------------------------//
void floatToByte(float value, uint8_t *outBuffer){
  FloatParts parts;
  floatToParts(value, parts);
  structToBytes(parts, buffer);
}

float byteToFloat(uint8_t *inBuffer){
  FloatParts received;
  bytesToStruct(buffer, received);
  return combineParts(received);
}
//-----------------------------------------------------------------------//

#endif