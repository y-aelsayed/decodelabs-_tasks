// 30% = 1228, 45% = 1842
//LED IS INVERTED DUE TO THE REQUIREMENT OF THE ACTIVE-LOW
#define ADCPIN 32
#define LEDPIN 25
#define wetThresh 1842
bool pumpOn = false;
void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  digitalWrite(LEDPIN, HIGH);
  pinMode(LEDPIN, OUTPUT);
  
}

void loop() {
  // put your main code here, to run repeatedly:
  int value = analogRead(ADCPIN);
  Serial.println(value);
  if (value <= 1228){
    pumpOn = true;
    
  }
  else if(value >= wetThresh) {
    pumpOn = false;
    
  } 

  if (pumpOn){
  Serial.println("DRY - Pump ON");
  digitalWrite(LEDPIN, LOW);
  }
  else {
  Serial.println("OK - Pump OFF");
  digitalWrite(LEDPIN, HIGH);
  }

  delay(500);
}


