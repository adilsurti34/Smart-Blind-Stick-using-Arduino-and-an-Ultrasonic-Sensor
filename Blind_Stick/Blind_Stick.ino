const int trigPin = 9;
const int echoPin = 10;
const int ledPin = 6;    // LED Pin
const int buzzerPin = 5; // Buzzer Pin
const int distanceThreshold = 35; // Distance threshold in cm
const unsigned long buzzDuration = 500; // Duration for buzzer to stay on (in milliseconds)

unsigned long previousMillis = 0;
bool isBuzzing = false;

void setup() { 
    pinMode(trigPin, OUTPUT);
    pinMode(echoPin, INPUT);
    pinMode(ledPin, OUTPUT);
    pinMode(buzzerPin, OUTPUT);
}

void loop() {
    // Clear the trigPin
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);
    
    // Trigger the sensor
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);
    
    // Read the echoPin
    long duration = pulseIn(echoPin, HIGH);
    int distanceCm = duration * 0.034 / 2; // Convert to cm

    // Check if the distance is below the threshold
    if (distanceCm < distanceThreshold) {
        if (!isBuzzing) {
            digitalWrite(buzzerPin, HIGH);  // Buzzer ON
            digitalWrite(ledPin, HIGH);      // LED ON  
            previousMillis = millis();        // Store the current time
            isBuzzing = true;                 // Set the flag
        }
    } else {
        digitalWrite(buzzerPin, LOW);   // Buzzer OFF
        digitalWrite(ledPin, LOW);       // LED OFF 
        isBuzzing = false;                // Reset the flag
    }
    // Turn off the buzzer after the specified duration
    if (isBuzzing && (millis() - previousMillis >= buzzDuration)) {
        digitalWrite(buzzerPin, LOW);   // Buzzer OFF
        digitalWrite(ledPin, LOW);       // LED OFF 
        isBuzzing = false;                // Reset the flag
    }

    delay(100); // Short delay to avoid rapid toggling
}
