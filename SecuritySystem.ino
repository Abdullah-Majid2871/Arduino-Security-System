
#include <Arduino.h>
#include <Keypad.h>

#define buzzerPin A0

// Define green and red led pin number, also red led means system needs action, green means system active
#define greenLED 10
#define redLED 11

// Define the trigger and echo pins for ultrasonic sensor
#define trigPin 12
#define echoPin 13

// Global Variables
char keys[4][4] = { // Create an array to represent the layout of the keypad
{'1','2','3','A'},
{'4','5','6','B'},
{'7','8','9','C'},
{'*','0','#','D'}
};
byte rowPins[4] {2,3,4,5}; // Define the row pins
byte colPins[4] {6,7,8,9}; // Define the column pins

// Objects
Keypad kpd = Keypad(makeKeymap(keys), rowPins, colPins, 4, 4); // Create a keypad object as part of the Keypad.h library

void setup() {
  Serial.begin(9600); // Set baud rate to 9600

  // Set trig and echo pins mode
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  // Set the led pins as output
  pinMode(greenLED, OUTPUT);
  pinMode(redLED, OUTPUT);

  // Set buzzer pin as output
  pinMode(buzzerPin, OUTPUT);

  digitalWrite(buzzerPin, LOW);
}

void loop() {
  static float stationaryDistance, duration {}; // float for the distance of the object to use as a guide. the duration float is used during calculations for the distance
  static bool reset = true; // used in loop
  static bool alert = false; // if owner should be alerted
  static String userInput; // String which will sotre userInput/password attempt
  static String password; // String which will store the user defined password

  if (!reset) {
    float distance {}; // distance away from sensor

    digitalWrite(redLED, LOW);
    digitalWrite(greenLED, HIGH);
    digitalWrite(buzzerPin, LOW);

    // sensor calculation code
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);
    duration = pulseIn(echoPin, HIGH);
    distance = (duration*.0343)/2; // set distance as the distance calculated

    if (distance > stationaryDistance + 0.5) { // if the object moved off the platform (0.5cm contingency)
      reset = true;
      alert = true;
    }
    
    if (kpd.getKeys()) { // Checks if there are any active keys
      for (size_t i{}; i < LIST_MAX; i++) { // Used to scan each key
        if (kpd.key[i].stateChanged) { // If the key changed state
          if (kpd.key[i].kstate == PRESSED) { // If the key was pressed (it could have also been held, released, or idle, must check if it was PRESSED)
            if (kpd.key[i].kchar == '*') {
              if (userInput == password) {
                userInput = "";
                password = "";
                reset = true;
              } else {
                userInput = "";
                reset = true;
                alert = true;
              }
            } else if (kpd.key[i].kchar == '#') {
              userInput = "";
            } else {
              userInput += kpd.key[i].kchar; // Return the key pressed
            }
          }
        }
      }
    }
  } else {
    digitalWrite(redLED, HIGH);
    digitalWrite(greenLED, LOW);

    if (alert) {
      digitalWrite(buzzerPin, HIGH);
      
      if (kpd.getKeys()) { // Checks if there are any active keys
        for (size_t i{}; i < LIST_MAX; i++) { // Used to scan each key
          if (kpd.key[i].stateChanged) { // If the key changed state
            if (kpd.key[i].kstate == PRESSED) { // If the key was pressed (it could have also been held, released, or idle, must check if it was PRESSED)
              if (kpd.key[i].kchar == '*') {
                if (userInput == password) {
                  userInput = "";

                  // sensor calculation code
                  digitalWrite(trigPin, LOW);
                  delayMicroseconds(2);
                  digitalWrite(trigPin, HIGH);
                  delayMicroseconds(10);
                  digitalWrite(trigPin, LOW);
                  duration = pulseIn(echoPin, HIGH);
                  digitalWrite(buzzerPin, LOW);

                  delay(1000);
                  stationaryDistance = (duration*.0343)/2; // set stationarydistance as the distance calculated

                  reset = false;
                  alert = false;
                } else {
                  userInput = "";
                }
              } else if (kpd.key[i].kchar == '#') {
                userInput = "";
              } else {
                userInput += kpd.key[i].kchar; // Return the key pressed
              }
            }
          }
        }
      }
    } else {
      digitalWrite(buzzerPin, LOW);
      if (kpd.getKeys()) { // Checks if there are any active keys
        for (size_t i{}; i < LIST_MAX; i++) { // Used to scan each key
          if (kpd.key[i].stateChanged) { // If the key changed state
            if (kpd.key[i].kstate == PRESSED) { // If the key was pressed (it could have also been held, released, or idle, must check if it was PRESSED)
              if (kpd.key[i].kchar == '*') {
                  // sensor calculation code
                  digitalWrite(trigPin, LOW);
                  delayMicroseconds(2);
                  digitalWrite(trigPin, HIGH);
                  delayMicroseconds(10);
                  digitalWrite(trigPin, LOW);
                  duration = pulseIn(echoPin, HIGH);

                  delay(1000);
                  stationaryDistance = (duration*.0343)/2; // set stationary distance as the distance calculated

                  reset = false;
              } else if (kpd.key[i].kchar == '#') {
                password = "";
              } else {
                password += kpd.key[i].kchar; // Return the key pressed
              }
            }
          }
        }
      }
    }
  }
  

  delay(10); // Small delay for stability
}

