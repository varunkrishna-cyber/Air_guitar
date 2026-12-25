// 4-String Air Guitar - Refined Strum Mechanics
// 4 Push Buttons (String Selector) + Ultrasonic Sensor (Pitch & Strum) + Passive Buzzer

const int string1 = 4;
const int string2 = 5;
const int string3 = 6;
const int string4 = 7;

const int trigPin = 9;
const int echoPin = 10;
const int buzzer = 11;

// Base frequencies for open strings (E3, A3, D4, G4)
const int baseNotes[] = {165, 220, 294, 392};

int selectedString = 0; // Default to String 1 (E3)
float previousDistance = 0;
unsigned long lastStrumTime = 0;

const float strumThreshold = 3.5; // Minimum hand movement in cm to trigger strum
const unsigned long debounceTime = 120; // Fast response for quick strumming

float readDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Short timeout (15000us ~ 2.5m max range) for faster loop response
  long duration = pulseIn(echoPin, HIGH, 15000); 
  if (duration == 0) return -1;

  return duration * 0.0343 / 2.0;
}

void setup() {
  Serial.begin(9600);

  pinMode(string1, INPUT_PULLUP);
  pinMode(string2, INPUT_PULLUP);
  pinMode(string3, INPUT_PULLUP);
  pinMode(string4, INPUT_PULLUP);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(buzzer, OUTPUT);

  previousDistance = readDistance();
  Serial.println("Air Guitar Ready! Hold a string button and strum in front of the sensor.");
}

void loop() {
  // 1. Select active string with push buttons
  if (digitalRead(string1) == LOW) selectedString = 0;
  else if (digitalRead(string2) == LOW) selectedString = 1;
  else if (digitalRead(string3) == LOW) selectedString = 2;
  else if (digitalRead(string4) == LOW) selectedString = 3;

  float currentDistance = readDistance();

  // 2. Process Strum Motion
  if (currentDistance > 3.0 && currentDistance < 40.0 && previousDistance > 3.0) {
    float movement = abs(currentDistance - previousDistance);

    // Strum triggered when movement speed crosses threshold
    if (movement >= strumThreshold && (millis() - lastStrumTime > debounceTime)) {
      
      // Map hand distance (5 cm to 35 cm) across 12 semitones (1 full octave)
      int fretShift = map(constrain((int)currentDistance, 5, 35), 5, 35, 0, 12);
      
      // Guitar pitch formula: Base Frequency * (2 ^ (fret / 12))
      float frequency = baseNotes[selectedString] * pow(2.0, fretShift / 12.0);

      // Faster strum movement = punchier note duration (100ms - 250ms)
      int noteDuration = map(constrain((int)movement, 4, 15), 4, 15, 250, 100);

      tone(buzzer, (int)frequency, noteDuration);

      lastStrumTime = millis();

      Serial.print("String ");
      Serial.print(selectedString + 1);
      Serial.print(" | Pos: ");
      Serial.print(currentDistance, 1);
      Serial.print("cm | Fret: +");
      Serial.print(fretShift);
      Serial.print(" | Freq: ");
      Serial.print((int)frequency);
      Serial.println("Hz");
    }
  }

  if (currentDistance > 0) {
    previousDistance = currentDistance;
  }

  delay(15); // Fast scanning rate for quick response
}