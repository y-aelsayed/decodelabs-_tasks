Soil Moisture Relay Controller

An Arduino-based system that reads soil moisture levels and controls a relay 
(e.g., for a water pump) based on the readings — useful for automated plant watering.

## Hardware
- ESP32 development board
- Soil moisture sensor
- Relay module
- Water pump (optional, depending on your setup)

## Features
- Wi-Fi connectivity for remote monitoring/control (if applicable)

## How It Works
The sensor continuously monitors soil moisture. When levels drop below a set 
threshold, the relay activates to trigger watering, then shuts off once the 
soil is sufficiently moist.

## Files
- `SoilMoistureSensor.ino` — main Arduino sketch

## Setup
1. Wire the soil moisture sensor and relay module to your Arduino according to the pin definitions in the `.ino` file.
2. Open `SoilMoistureSensor.ino` in the Arduino IDE.
3. Select your board and port.
4. Upload the sketch.

## License
Feel free to use and modify for personal or educational projects.