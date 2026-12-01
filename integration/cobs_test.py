#!/usr/bin/env -S uv run --script
# /// script
# requires-python = ">=3.10"
# dependencies = [
#     "cobs>=1.2.2,<2",
#     "pyserial>=3.5,<4",
# ]
# ///
"""Interactive COBS serial test for the Pico firmware."""

import argparse
import threading

import serial
from cobs import cobs


PACKET_DELIMITER = b"\x00"
MAX_PAYLOAD_SIZE = 250


def receive_packets(connection: serial.Serial, stop: threading.Event) -> None:
    while not stop.is_set():
        encoded = connection.read_until(PACKET_DELIMITER)
        if not encoded:
            continue
        if not encoded.endswith(PACKET_DELIMITER):
            print("\nDiscarded an incomplete packet")
            continue

        try:
            payload = cobs.decode(encoded[:-1])
        except cobs.DecodeError as error:
            print(f"\nInvalid COBS packet: {error}")
            continue

        print(f"\n{payload.decode('utf-8', errors='replace')}")


def main() -> None:
    parser = argparse.ArgumentParser(description="Send COBS packets to a Pico over USB serial")
    parser.add_argument("port", help="Pico serial device, for example /dev/ttyACM0")
    parser.add_argument("--baud", type=int, default=115200)
    args = parser.parse_args()

    stop = threading.Event()
    with serial.Serial(args.port, args.baud, timeout=0.2) as connection:
        receiver = threading.Thread(
            target=receive_packets,
            args=(connection, stop),
            daemon=True,
        )
        receiver.start()

        print("Enter text to send. Press Ctrl-C or Ctrl-D to quit.")
        try:
            while True:
                payload = input("> ").encode("utf-8")
                if len(payload) > MAX_PAYLOAD_SIZE:
                    print(f"Message is too long ({len(payload)} bytes); maximum is {MAX_PAYLOAD_SIZE}")
                    continue
                connection.write(cobs.encode(payload) + PACKET_DELIMITER)
                connection.flush()
                print(f"Sent: {payload.decode('utf-8')}")
        except (EOFError, KeyboardInterrupt):
            print()
        finally:
            stop.set()
            receiver.join(timeout=1)


if __name__ == "__main__":
    main()
