const int TRIG = 9;
const int ECHO = 10;

const int RED   = 3;
const int GREEN = 5;
const int BLUE  = 6;
const int BUZZ  = 8;

unsigned long lastBeep = 0;
int beepInterval = 0;
bool beepState = false;

void setup() {
  Serial.begin(9600);
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  pinMode(RED,   OUTPUT);
  pinMode(GREEN, OUTPUT);
  pinMode(BLUE,  OUTPUT);
  pinMode(BUZZ,  OUTPUT);
  Serial.println("Parking sensor ready!");
}

float measureDistance() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  long duration = pulseIn(ECHO, HIGH, 30000);
  if (duration == 0) return -1;
  return (duration * 0.0343) / 2.0;
}

void setColor(int r, int g, int b) {
  analogWrite(RED,   r);
  analogWrite(GREEN, g);
  analogWrite(BLUE,  b);
}

void handleBeep() {
  if (beepInterval == 0) {
    digitalWrite(BUZZ, LOW);
    return;
  }
  unsigned long now = millis();
  if (now - lastBeep >= (unsigned long)beepInterval) {
    beepState = !beepState;
    digitalWrite(BUZZ, beepState);
    lastBeep = now;
  }
}

void loop() {
  float dist = measureDistance();

  if (dist < 0) {
    setColor(0, 0, 0);
    beepInterval = 0;
    Serial.println("-- out of range");

  } else if (dist < 10) {
    setColor(255, 0, 0);      // red
    beepInterval = 50;
    Serial.print("STOP!       ");
    Serial.print(dist, 1);
    Serial.println(" cm");

  } else if (dist < 20) {
    setColor(255, 80, 0);     // orange
    beepInterval = 150;
    Serial.print("Very close  ");
    Serial.print(dist, 1);
    Serial.println(" cm");

  } else if (dist < 40) {
    setColor(255, 255, 0);    // yellow
    beepInterval = 350;
    Serial.print("Close       ");
    Serial.print(dist, 1);
    Serial.println(" cm");

  } else {
    setColor(0, 255, 0);      // green
    beepInterval = 0;
    Serial.print("Clear       ");
    Serial.print(dist, 1);
    Serial.println(" cm");
  }

  handleBeep();
  delay(100);
}
