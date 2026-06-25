#include <SoftwareServo.h>

// Map physical pins to Arduino software pin numbers
const int SERVO1_PIN = 4; // Physical Pin 3
const int SERVO2_PIN = 1; // Physical Pin 6
const int LED_PIN = 0;    // Physical Pin 5 (PB0)

SoftwareServo servo1;
SoftwareServo servo2;

int angle = 0;           // Current angle of the servos
int stepSize = 1;        // How many degrees to move per step
unsigned long lastRefreshTime = 0;
unsigned long lastMoveTime = 0;

const int moveInterval = 20; // Lower = faster sweep, Higher = slower sweep (in ms)

void setup() {
  // Attach the servos to their respective pins
  servo1.attach(SERVO1_PIN);
  servo2.attach(SERVO2_PIN);
  
  // Initialize the LED pin as an output
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, HIGH); // Turn on LED to show it's running
}

void loop() {
  unsigned long currentTime = millis();

  // Handle the slow sweep timing
  if (currentTime - lastMoveTime >= moveInterval) {
    lastMoveTime = currentTime;
    
    // Update the angle
    angle += stepSize;
    
    // Reverse direction if boundaries are hit
    if (angle >= 180 || angle <= 0) {
      stepSize = -stepSize; 
    }
    
    // Command the servos to move
    servo1.write(angle);
    servo2.write(180 - angle); // Move servo 2 in the opposite direction for contrast
  }

  // CRITICAL for SoftwareServo: This must be called at least once every 20ms
  // to maintain the pulse signal to the servos.
  if (currentTime - lastRefreshTime >= 20) {
    lastRefreshTime = currentTime;
    SoftwareServo::refresh();
  }
}