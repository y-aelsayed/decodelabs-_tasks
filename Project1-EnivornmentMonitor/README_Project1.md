Smart Environmental Monitor:
Reads the humidity and temperature and displays the readings on an on a 16x2 I2C LCD screen.

Hardware:
ESP32
DHT22 sensor
16x2 LCD screen (I2C)

Wiring:
Pin 1 on DHT22 to 3V3 pin on ESP32
Pin 2 (Data pin) on DHT22 to GPIO 2 pin on ESP 32
pin 4 GND on DHT22 to GND pin on ESP 32

GND pin on the LCD screen to GND pin on ESP32
VCC pin on the LCD screen to 3V3 on ESP32
SDA pin on the LCD screen to GPIO 21 pin on ESP32
SCL pin on the LCD screen to GPIO 22 pin on ESP32

Libraries:
DHT sensor library
LiquidCrystal_I2C

Setup:
1. Install all libraries above via Arduino IDE's Device Manager
2. Select your ESP32 board under Tools -> Board
3. Upload the sketch
4. Open serial monitor at 115200 baud to see readings alongside the LCD display