#define GAS_PIN    34   // MQ2 A0
#define RED_LED    26
#define GREEN_LED  27

int gasLimit = 1500;                 // change after checking Serial Monitor
unsigned long previousMillis = 0;
const long blinkInterval = 300;      // red LED blink speed (ms)
bool redState = false;

void setup() {
  Serial.begin(115200);
  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);

  // Quick LED test at startup
  digitalWrite(RED_LED, HIGH);
  digitalWrite(GREEN_LED, HIGH);
  delay(1000);
  digitalWrite(RED_LED, LOW);
  digitalWrite(GREEN_LED, LOW);

  Serial.println("MQ2 warming up...");
  delay(20000);                      // 20 sec warm-up (use 120000 for best accuracy)
  Serial.println("System ready");
}

void loop() {
  int gasValue = analogRead(GAS_PIN);
  Serial.print("Gas value: ");
  Serial.println(gasValue);

  if (gasValue >= gasLimit) {
    // Abnormal air: red blinks, green OFF
    digitalWrite(GREEN_LED, LOW);

    unsigned long currentMillis = millis();
    if (currentMillis - previousMillis >= blinkInterval) {
      previousMillis = currentMillis;
      redState = !redState;
      digitalWrite(RED_LED, redState);
    }
    Serial.println("WARNING! GAS LEVEL HIGH");
  } else {
    // Normal air: green ON, red OFF
    digitalWrite(GREEN_LED, HIGH);
    digitalWrite(RED_LED, LOW);
    redState = false;
  }

  delay(100);
}