#define TRIG_PIN 9
#define ECHO_PIN 10

const float TANK_DEPTH = 13.0;

float filteredDistance = 0;
const float filterFactor = 0.15;

float getDistanceCM() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000UL);
  if (duration == 0) return -1;
  return (duration * 0.034) / 2.0;
}

void setup() {
  Serial.begin(9600);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  filteredDistance = getDistanceCM();
}

void loop() {
  float rawDist = getDistanceCM();
  if (rawDist <= 0) return;

  filteredDistance = (filterFactor * rawDist) + ((1 - filterFactor) * filteredDistance);

  float waterLevelPercent = 100 - ((filteredDistance / TANK_DEPTH) * 100);
  if (waterLevelPercent < 0) waterLevelPercent = 0;
  if (waterLevelPercent > 100) waterLevelPercent = 100;

  Serial.print("Level: ");
  Serial.print(waterLevelPercent);
  Serial.print(", Distance:");
  Serial.println(filteredDistance);

  delay(200);
}
