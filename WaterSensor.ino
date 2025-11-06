#define WaterSensor A0
#define Trig 12
#define Echo 11
#define Relay 2

int WaterLevel = 0;
int duration = 0;
int distance = 0;


void setup() {
 Serial.begin(9600);
 pinMode(WaterSensor, INPUT);
 pinMode(Trig, OUTPUT);
 pinMode(Echo, INPUT);
 pinMode(Relay, OUTPUT);
}

void loop() {
  WaterLevel = analogRead(WaterSensor);

  if (WaterLevel >= 1)
  {
    Serial.println("Water has been detected");
    digitalWrite(Trig, LOW);
    delayMicroseconds(2);
    
    digitalWrite(Trig, HIGH);
    delayMicroseconds(10);
    digitalWrite(Trig, LOW);

    duration = pulseIn(Echo, HIGH);

    distance = duration * 0.034/2;

    Serial.print("Distance: ");
    Serial.print(distance);
    Serial.println("cm");
    delay(5000);
    if (distance < 50)
    {
      digitalWrite(Relay,HIGH);
      delay(1000);
      digitalWrite(Relay,LOW);
      delay(1000);
    }
  }
  else
  {
    Serial.println("No water has been detected refill the tank");

  }

  delay(5000);
}
