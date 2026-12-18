int soilPin = A0;      // Analogowy czujnik wilgotności gleby
int relaySetPin = 7;   // Pin impulsu załączenia (SET) przekaźnika
int pulseMs = 800;      // Długość impulsu sterującego przekaźnikiem (ms)

String str = "";
String sm = "";
int cmdType = -1;
int pumpCmd = 0;             // 0 - wyłączona, >0 - włączona
bool pumpState = false;      // Aktualny stan przekaźnika
 
// SET - załączyć przekaźnik
void turnPumpOn() {
  digitalWrite(relaySetPin, HIGH);
  delay(pulseMs);
  pumpState = true;
}

// RESET - wyłączyć przekaźnik
void turnPumpOff() {
  digitalWrite(relaySetPin, LOW);
  delay(pulseMs);
  pumpState = false;
}

// Odczyt wilgotności gleby w procentach (0-100%)
float readSoilMoisturePercent() {
  int raw = analogRead(soilPin);
  int dryValue = 850; // przykładowa wartość ADC w suchej glebie (do kalibracji)
  int wetValue = 350; // przykładowa wartość ADC w mokrej glebie (do kalibracji)

  float percent = (float)(dryValue - raw) / (float)(dryValue - wetValue) * 100.0;
  if (percent < 0.0) percent = 0.0;
  if (percent > 100.0) percent = 100.0;
  return percent;
}

void setup() {
  Serial.begin(9600);
  Serial.setTimeout(50);

  pinMode(relaySetPin, OUTPUT);
  digitalWrite(relaySetPin, LOW);
}

void loop() {
  cmdType = -1;
  str = "";

  if (Serial.available() > 0) {
    str = Serial.readStringUntil('\n');
    str.trim();

    if (str == "cel") 
    {
      cmdType = 2;
    } 
    else if (str.startsWith("pom") && str.length() > 3) 
    {
      sm = str.substring(3);
      sm.trim();
      pumpCmd = sm.toInt();
      cmdType = 1;
    } 
    else if (str.startsWith("mos") && str.length() > 3) 
    {
      // Zachowana zgodność z wcześniejszym nazewnictwem komendy "mos <wartość>"
      sm = str.substring(3);
      sm.trim();
      pumpCmd = sm.toInt();
      cmdType = 1;
    }
  }

  switch (cmdType) {
    case 1: {
      if(pumpCmd == 0) break;
      turnPumpOn();
      Serial.println(pumpCmd);
      delay(pumpCmd);
      turnPumpOff();
      break;
    }

    case 2: 
    {
      // Zwraca pomiar wilgotności gleby
      float moist = readSoilMoisturePercent();
      Serial.println(moist, 2);
      break;
    }

    default:
      break;
  }

  delay(100);
}