#include <ESP32Servo.h> 

Servo myservo1;          // create first servo object
Servo myservo2;          // create second servo object

int servoPin1 = 18;      // GPIO pin for first servo
int servoPin2 = 5;      // GPIO pin for second servo

int raindrops = 15;
int waterLevelSensor = 2;
int pinLED = 26;

void setup() {
  // Allow allocation of all timers
  ESP32PWM::allocateTimer(0);
  ESP32PWM::allocateTimer(1);
  ESP32PWM::allocateTimer(2);
  ESP32PWM::allocateTimer(3);

  // Configure both servos
  myservo1.setPeriodHertz(50);          // Standard 50 Hz servo
  myservo2.setPeriodHertz(50);

  // Attach both servos to their respective pins
  myservo1.attach(servoPin1, 500, 2400); // min and max pulse width
  myservo2.attach(servoPin2, 500, 2400);

  myservo1.write(0);
  myservo2.write(0);

  pinMode(raindrops, OUTPUT);
  pinMode(waterLevelSensor, OUTPUT);
  pinMode(pinLED, OUTPUT);
  Serial.begin(115200);
}

void loop() {

  int analogdropsvalue = analogRead(raindrops);
  int waterLevelSensorvalue = analogRead(waterLevelSensor);

  if(analogdropsvalue<2500 || waterLevelSensorvalue>250 ){

  myservo1.write(180);
  myservo2.write(180);
  digitalWrite(pinLED, HIGH);
  } else{
  
  myservo1.write(0);
  myservo2.write(0);
  digitalWrite(pinLED, LOW);

}
Serial.print("Raindrops Sensor: ");
Serial.print(analogdropsvalue);


Serial.print("  |  Water Level Sensor: ");
Serial.println(waterLevelSensorvalue);
 
delay(2);
}
