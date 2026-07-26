#include <WiFi.h>
#include <PubSubClient.h>
#include "secrets.h"
#define PINTRIG 5
#define PINECHO 18

WiFiClient espClient;
PubSubClient client(espClient);

unsigned long previousMillis = 0;
const unsigned long interval = 2000;

void callback(char* topic, byte* payload, unsigned int length){
  Serial.print("Topic: ");
  Serial.println(topic);
  String message = "";
  for(int i = 0; i < length; i++){
    message +=(char)payload[i];
    Serial.print((char)payload[i]);
  }
  Serial.println();
 
}
void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  pinMode(PINTRIG, OUTPUT);
  pinMode(PINECHO, INPUT);

  WiFi.begin("Wokwi-GUEST","");
  int notConnectedCount = 0;
  while(WiFi.status() != WL_CONNECTED && notConnectedCount < 50){
    delay(500);
    Serial.print(".");
    notConnectedCount++;
    
  }
  if(WiFi.status() != WL_CONNECTED){
    ESP.restart();
  }
  Serial.println("Connected!");
  Serial.println(WiFi.localIP());
  client.setServer("io.adafruit.com", 1883);
  client.setCallback(callback);

}

void loop() {
  // put your main code here, to run repeatedly:
  unsigned long currentMillis = millis();
  client.loop();
  
  
  if(!client.connected()){
    
    if(client.connect("yousef-180922", AIO_USERNAME, AIO_KEY)){
      Serial.println("MQTT connected");
      
    }
    else {
      Serial.print("Failed, rc=");
      Serial.println(client.state());
    }
  }
  if(client.connected()){

    if((currentMillis - previousMillis) >= interval ){
      digitalWrite(PINTRIG, LOW);
      delayMicroseconds(2);
      digitalWrite(PINTRIG, HIGH);
      delayMicroseconds(10);
      digitalWrite(PINTRIG, LOW);
      long duration = pulseIn(PINECHO, HIGH);
      float distance = ((float)duration/2) * 0.0343;
      previousMillis = currentMillis;
        if(duration == 0){
        Serial.println("Sensor error");
        return;
}
      Serial.print("Distance: ");
      Serial.println(distance);
      char payload[10];
      dtostrf(distance, 4, 2, payload);
      bool ok = client.publish("y_aelsayed/feeds/distance", payload);
      Serial.println(ok ? "Published" : "Published Failed" );
    }
    
    
  }
  
}
