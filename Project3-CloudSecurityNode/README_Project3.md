# Cloud-Connected Security Node

An ESP32-based IoT telemetry system built as Project 3 of the Decode Labs IoT Internship. Streams live distance readings from an ultrasonic sensor to a cloud dashboard over WiFi/MQTT.

## Hardware
- ESP32 development board
- HC-SR04 ultrasonic distance sensor (Trig → GPIO 5, Echo → GPIO 18)

## Features
- **WiFi connectivity** with bounded retry logic — if the device fails to connect after a set number of attempts, it performs a hardware restart (`ESP.restart()`) rather than hanging indefinitely
- **MQTT telemetry** — publishes live distance readings to [Adafruit IO](https://io.adafruit.com), a cloud IoT dashboard, using the standard `username/feeds/feed-key` topic format
- **Non-blocking timing** — sensor sampling and publishing run on a `millis()`-based interval, keeping the main loop responsive
- **Sensor timeout handling** — detects failed ultrasonic reads (`pulseIn()` returning 0) and skips publishing invalid data
- **Static memory payload formatting** — uses `dtostrf()` to convert sensor readings into a fixed-size `char` buffer instead of a dynamically allocated `String`, avoiding memory fragmentation on long-running devices

## Key concepts demonstrated
- WiFi stack configuration and reconnection reliability patterns
- MQTT publish/subscribe telemetry protocols
- Cloud dashboard integration (Adafruit IO)
- Ultrasonic time-of-flight distance measurement
- Memory-safe payload serialization for embedded systems

## Setup
This project requires an Adafruit IO account and API key. Credentials are loaded from a `secrets.h` file (excluded from version control via `.gitignore`):

```cpp
#define AIO_USERNAME "your-username"
#define AIO_KEY "your-aio-key"
```

## Notes
- Tested and verified in the [Wokwi](https://wokwi.com) ESP32 simulator, with live data confirmed landing on the Adafruit IO dashboard, before hardware deployment