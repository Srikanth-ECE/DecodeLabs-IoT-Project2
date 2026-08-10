#define SOIL_PIN 34
#define RELAY_PIN 26

const int ADC_DRY = 3200;
const int ADC_WET = 1200;

const float ALPHA = 0.2;

const float PUMP_ON_THRESHOLD = 30.0;
const float PUMP_OFF_THRESHOLD = 45.0;

float filteredADC = 0;
bool pumpState = false;

unsigned long previousMillis = 0;
const unsigned long readInterval = 1000;

void setup() {
  Serial.begin(115200);

  digitalWrite(RELAY_PIN, HIGH);
  pinMode(RELAY_PIN, OUTPUT);

  pinMode(SOIL_PIN, INPUT);

  filteredADC = analogRead(SOIL_PIN);

  Serial.println("Automated Irrigation Controller");
  Serial.println("--------------------------------");
  Serial.println("System Ready");
}

void loop() {
  unsigned long currentMillis = millis();

  if (currentMillis - previousMillis >= readInterval) {
    previousMillis = currentMillis;

    int rawADC = analogRead(SOIL_PIN);

    filteredADC =
      (ALPHA * rawADC) +
      ((1.0 - ALPHA) * filteredADC);

    int moisture = map(
      (int)filteredADC,
      ADC_DRY,
      ADC_WET,
      0,
      100
    );

    moisture = constrain(moisture, 0, 100);

    if (moisture < PUMP_ON_THRESHOLD) {
      pumpState = true;
    }
    else if (moisture > PUMP_OFF_THRESHOLD) {
      pumpState = false;
    }

    if (pumpState) {
      digitalWrite(RELAY_PIN, LOW);
    }
    else {
      digitalWrite(RELAY_PIN, HIGH);
    }

    Serial.print("Raw ADC: ");
    Serial.print(rawADC);

    Serial.print(" | Filtered ADC: ");
    Serial.print((int)filteredADC);

    Serial.print(" | Moisture: ");
    Serial.print(moisture);

    Serial.print("% | Pump: ");

    if (pumpState) {
      Serial.println("ON");
    }
    else {
      Serial.println("OFF");
    }
  }
}