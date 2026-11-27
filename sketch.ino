const int LDR_PIN    = 34;
const int RGB_R_PIN  = 18;
const int RGB_G_PIN  = 19;
const int RGB_B_PIN  = 21;
const int BTN_MODE   = 25;   // Change color mode
const int BTN_TIMER  = 26;   // Add 5 min timer / start/cancel
const int MODE_FOCUS = 0;   // Blue
const int MODE_SLEEP = 1;   // Warm
int currentMode = MODE_FOCUS;
int timerMinutes = 0;                 
bool timerRunning = false;
unsigned long timerEndTime = 0;       
const int BTN_POWER = 27;   // New power ON/OFF button
bool lampOn = false;         // Lamp starts ON
int lastMode = MODE_FOCUS;  // To restore mode after turning ON

// -------- SETUP --------
void setup() {
  Serial.begin(115200);

  pinMode(LDR_PIN, INPUT);

  pinMode(RGB_R_PIN, OUTPUT);
  pinMode(RGB_G_PIN, OUTPUT);
  pinMode(RGB_B_PIN, OUTPUT);

  pinMode(BTN_MODE, INPUT_PULLUP);
  pinMode(BTN_TIMER, INPUT_PULLUP);
  pinMode(BTN_POWER, INPUT_PULLUP);      // Start OFF
  setColor(0, 0, 0);     // Ensure LED is off

  Serial.println("Lamp Started (OFF)");


  Serial.println("Lamp Started (FOCUS mode)");
}

// -------- CHANGE COLOR --------
void setColor(int r, int g, int b) {
  analogWrite(RGB_R_PIN, r);
  analogWrite(RGB_G_PIN, g);
  analogWrite(RGB_B_PIN, b);
}

// -------- MAIN LOOP --------
void loop() {

  // ---------------- BUTTON: MODE (change color) ----------------
  if (digitalRead(BTN_MODE) == LOW) {
    if (currentMode == MODE_FOCUS) {
      currentMode = MODE_SLEEP;
    } else {
      currentMode = MODE_FOCUS;
}

    if (currentMode == MODE_FOCUS)
      Serial.println("Mode: FOCUS (Blue)");
    else
      Serial.println("Mode: SLEEP (Warm)");

    delay(200);  
  }

  // -------- POWER BUTTON (ON/OFF) --------
if (digitalRead(BTN_POWER) == LOW) {

  if (lampOn) {
    // Turn lamp OFF
    lampOn = false;
    lastMode = currentMode;  // Save mode for later
    setColor(0, 0, 0);
    Serial.println("Lamp OFF (manual)");
  }
  else {
    // Turn lamp ON again
    lampOn = true;
    currentMode = lastMode;  // Restore mode
    Serial.println("Lamp ON (restored previous mode)");
  }

  delay(250); // debounce
}


  // ---------------- BUTTON: TIMER (set/start/cancel) ----------------
  if (digitalRead(BTN_TIMER) == LOW) {

    if (!timerRunning) {
      timerMinutes += 1;
      if (timerMinutes > 30) timerMinutes = 1;

      timerRunning = true;
      timerEndTime = millis() + (timerMinutes * 60UL * 1000UL);

      Serial.print("Timer started for ");
      Serial.print(timerMinutes);
      Serial.println(" minutes.");
    } else {
      timerRunning = false;
      timerMinutes = 0;
      Serial.println("Timer cancelled.");
    }

    delay(200);  
  }

  // ---------------- TIMER CHECK ----------------
  if (timerRunning && millis() >= timerEndTime) {
    timerRunning = false;
    timerMinutes = 0;
    lampOn=false;
    setColor(0, 0, 0);

    Serial.println("Timer finished. Lamp OFF.");
  }

  // ---------------- READ LDR FOR BRIGHTNESS ----------------
  int raw = analogRead(LDR_PIN);
  int brightness = map(raw, 0, 4095, 0, 255);

  if (currentMode == MODE_SLEEP && brightness > 120) {
    brightness = 120;
  }

  // ---------------- SET COLOR BASED ON MODE ----------------
  if (lampOn && (!timerRunning || millis() < timerEndTime)) {
    if (currentMode == MODE_FOCUS) {
      setColor(0, 0, brightness);
    } else {
      setColor(brightness, brightness / 4, 0);
    }
  }

  delay(50);
}
