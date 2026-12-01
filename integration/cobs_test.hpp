#pragma once

#include <Arduino.h>
#include <PacketSerial.h>
#include <cstring>

constexpr size_t RESPONSE_BUFFER_SIZE = 256;
constexpr char RESPONSE_PREFIX[] = "Recv: ";
constexpr unsigned long BLINK_INTERVAL_MS = 500;

PacketSerial packet_serial;
unsigned long last_blink_ms = 0;
bool led_on = false;

void on_packet_received(const uint8_t* buffer, size_t size) {
    uint8_t response[RESPONSE_BUFFER_SIZE];
    constexpr size_t prefix_size = sizeof(RESPONSE_PREFIX) - 1;

    memcpy(response, RESPONSE_PREFIX, prefix_size);

    const size_t maximum_payload_size = RESPONSE_BUFFER_SIZE - prefix_size;
    const size_t payload_size = size < maximum_payload_size ? size : maximum_payload_size;
    memcpy(response + prefix_size, buffer, payload_size);

    packet_serial.send(response, prefix_size + payload_size);
}

void setup() {
    pinMode(LED_BUILTIN, OUTPUT);
    Serial.begin(115200);
    packet_serial.setStream(&Serial);
    packet_serial.setPacketHandler(&on_packet_received);
}

void loop() {
    packet_serial.update();

    const unsigned long now = millis();
    if (now - last_blink_ms >= BLINK_INTERVAL_MS) {
        last_blink_ms = now;
        led_on = !led_on;
        digitalWrite(LED_BUILTIN, led_on);
    }
}
