#pragma once
#include <SPI.h>
#include <SD.h>

namespace {
constexpr uint8_t SD_CS_PIN = 9;
constexpr uint8_t SD_SCLK_PIN = 10;
constexpr uint8_t SD_MOSI_PIN = 11;
constexpr uint8_t SD_MISO_PIN = 12;
constexpr char TEST_FILE[] = "/sd_test.txt";
}

void setup(void) {
  Serial.begin(115200);
  while (!Serial) {
    delay(10);
  }

  SPI1.setSCK(SD_SCLK_PIN);
  SPI1.setMOSI(SD_MOSI_PIN);
  SPI1.setMISO(SD_MISO_PIN);
  SPI1.setCS(SD_CS_PIN);
  SPI1.begin();

  Serial.println("Initializing SD card on SPI1...");
  if (!SD.begin(SD_CS_PIN, SPI1)) {
    Serial.println("SD card initialization failed");
    return;
  }

  Serial.println("SD card initialized successfully");
  Serial.print("Card size: ");
  Serial.print(SD.size64() / (1024ULL * 1024ULL));
  Serial.println(" MB");

  SD.remove(TEST_FILE);
  File testFile = SD.open(TEST_FILE, FILE_WRITE);
  if (!testFile) {
    Serial.println("Failed to create test file");
    return;
  }

  testFile.println("SD card write test passed");
  testFile.close();

  testFile = SD.open(TEST_FILE, FILE_READ);
  if (!testFile) {
    Serial.println("Failed to reopen test file");
    return;
  }

  Serial.print("Read back: ");
  while (testFile.available()) {
    Serial.write(testFile.read());
  }
  testFile.close();
  Serial.println("SD card read/write test completed");
}

void loop(void) {

}
