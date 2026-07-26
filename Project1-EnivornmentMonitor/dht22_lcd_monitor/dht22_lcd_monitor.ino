#include "DHT.h"
#include <LiquidCrystal_I2C.h>
#define DHTPIN 2
#define DHTTYPE DHT22
DHT x(DHTPIN, DHTTYPE);
LiquidCrystal_I2C lcd (0x27, 16, 2);
unsigned long previousMillis = 0;
const unsigned long v = 2000;

void setup() {
  // put your setup code here, to run once:
Serial.begin(115200);
x.begin();
lcd.begin(16, 2);
 lcd.init();
lcd.backlight();
}

void loop() {
  // put your main code here, to run repeatedly:
unsigned long currentMillis = millis();
if((currentMillis - previousMillis) >= v ){
float humid = x.readHumidity();
float temp = x.readTemperature();
previousMillis = currentMillis;
if(isnan(humid) || isnan(temp)){
  Serial.println("Sensor error");
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Sensor error");
  return;
}

Serial.print("Humidity: ");
Serial.print(humid);
Serial.print(" % Temp: ");
Serial.println(temp);
lcd.clear();
lcd.setCursor(0,0);
lcd.print("Humidity: ");
lcd.print(humid);
lcd.setCursor(0,1);
lcd.print("Temp: ");
lcd.print(temp);


}



}

