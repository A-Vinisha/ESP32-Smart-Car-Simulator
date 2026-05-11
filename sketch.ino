// -------- COMPLETE VEHICLE DASHBOARD LIGHT CONTROL WITH RGB AMBIENT -------

// ----------------------- DOOR ALERT PINS -----------------------
const int driverSwitch = 12;   // Driver door pushbutton (changed from 14)
const int passSwitch   = 13;   // Passenger door pushbutton
const int driverYellow = 26;   // Driver door yellow LED
const int driverRed    = 25;   // Driver door red LED
const int passYellow   = 33;   // Passenger door yellow LED
const int passRed      = 32;   // Passenger door red LED
int driverStage = 0;
int passStage   = 0;

// ----------------------- ANTI GLARE DIMMER PINS -----------------------
const int hledPin = 5;
const int hldrPin = 34;        // Headlight LDR
const int hnormalBrightness = 500;
const int hdimBrightness = 30;
const int hthreshold = 2500;
int hcurrentBrightness = hnormalBrightness;

// ----------------------- AUTO CABIN LIGHTS PINS -----------------------
int ldrPin = 4;       // Cabin LDR
int potPin = 2;       // Cabin brightness pot
int ledPin = 15;      // Cabin LED (PWM)
int darknessThreshold = 450;
const int sampleSize = 10;
int currentBrightness = 0;

// ----------------------- RGB AMBIENT LIGHTING PINS -----------------------
const int rgbPotPin      = 35;  // RGB brightness pot (changed from 34)
const int rgbButtonPin   = 22;  // RGB mode button (changed from 23)
const int rgbGreenPin    = 16;  // Lounge Cruise (changed from 4)
const int rgbRedPin      = 17;  // Sport Pulse (changed from 18)  
const int rgbBluePin     = 21;  // Urban/Lounge (changed from 19)
const int rgbLockPin     = 14;  // Child lock switch (was 14, now available)
const int rgbLockLedPin  = 27;  // Lock indicator (new)

// RGB Mode variables
int rgbMode = -1;
int lastButtonState = HIGH;
unsigned long lastClickTime = 0;
const unsigned long dblClickWindow = 400;
unsigned long m1_lastToggle = 0; bool m1_blueOn = false;
unsigned long m2_lastToggle = 0; bool m2_redOn = false;
unsigned long m3_cycleStart = 0;
bool rgbLocked = false; int lockedMode = -1; int lockedBrightness = 0;

void setup() {
  Serial.begin(9600);  // Fixed: moved to top
  Serial.println("COMPLETE VEHICLE DASHBOARD LIGHT CONTROL Starting...");

  // Door Alert setup
  pinMode(driverSwitch, INPUT_PULLUP);
  pinMode(passSwitch, INPUT_PULLUP);
  pinMode(driverYellow, OUTPUT); pinMode(driverRed, OUTPUT);
  pinMode(passYellow, OUTPUT); pinMode(passRed, OUTPUT);

  // Anti Glare setup
  ledcAttach(hledPin, 5000, 8);

  // Cabin lights setup
  pinMode(ledPin, OUTPUT);

  // RGB Ambient setup
  pinMode(rgbGreenPin, OUTPUT); pinMode(rgbRedPin, OUTPUT); pinMode(rgbBluePin, OUTPUT);
  pinMode(rgbButtonPin, INPUT_PULLUP);
  pinMode(rgbLockPin, INPUT_PULLUP);
  pinMode(rgbLockLedPin, OUTPUT);
  
  clearAllRGB();
  digitalWrite(rgbLockLedPin, LOW);
}

void loop() {
  // Run all systems in parallel (non-blocking where possible)
  
  doorAlertSystem();
  antiGlareDimmer();
  autoCabinLights();
  rgbAmbientSystem();
  
  delay(50);  // Main loop timing
}

// ----------------------- DOOR ALERT SYSTEM -----------------------
void doorAlertSystem() {
  static unsigned long lastDoorCheck = 0;
  if (millis() - lastDoorCheck < 100) return;
  lastDoorCheck = millis();

  int driverState = digitalRead(driverSwitch);
  int passState = digitalRead(passSwitch);

  // Driver door logic (fixed stage progression)
  if (driverState == LOW) {
    if (driverStage == 0) {
      // Stage 1: Yellow blinks 3x
      for (int i = 0; i < 3; i++) {
        digitalWrite(driverYellow, HIGH); digitalWrite(driverRed, LOW);
        delay(200);  // Reduced for responsiveness
        digitalWrite(driverYellow, LOW);
        delay(200);
      }
      driverStage = 1;
    } else if (driverStage == 1) {
      // Stage 2: Alternate blink
      static bool driverBlink = false;
      driverBlink = !driverBlink;
      if (driverBlink) {
        digitalWrite(driverYellow, HIGH); digitalWrite(driverRed, LOW);
      } else {
        digitalWrite(driverYellow, LOW); digitalWrite(driverRed, HIGH);
      }
    }
  } else {
    digitalWrite(driverYellow, LOW); digitalWrite(driverRed, LOW);
    driverStage = 0;
  }

  // Passenger door logic (identical)
  if (passState == LOW) {
    if (passStage == 0) {
      for (int i = 0; i < 3; i++) {
        digitalWrite(passYellow, HIGH); digitalWrite(passRed, LOW);
        delay(200);
        digitalWrite(passYellow, LOW);
        delay(200);
      }
      passStage = 1;
    } else if (passStage == 1) {
      static bool passBlink = false;
      passBlink = !passBlink;
      if (passBlink) {
        digitalWrite(passYellow, HIGH); digitalWrite(passRed, LOW);
      } else {
        digitalWrite(passYellow, LOW); digitalWrite(passRed, HIGH);
      }
    }
  } else {
    digitalWrite(passYellow, LOW); digitalWrite(passRed, LOW);
    passStage = 0;
  }
}

// ----------------------- ANTI GLARE DIMMER -----------------------
void antiGlareDimmer() {
  static unsigned long lastDimCheck = 0;
  if (millis() - lastDimCheck < 100) return;
  lastDimCheck = millis();

  int hldrValue = analogRead(hldrPin);
  int targetBrightness = (hldrValue > hthreshold) ? hdimBrightness : hnormalBrightness;
  
  if (targetBrightness != hcurrentBrightness) {
    int step = (targetBrightness > hcurrentBrightness) ? 5 : -5;
    hcurrentBrightness += step;
    if ((step > 0 && hcurrentBrightness > targetBrightness) || 
        (step < 0 && hcurrentBrightness < targetBrightness)) {
      hcurrentBrightness = targetBrightness;
    }
    ledcWrite(hledPin, hcurrentBrightness);
  }
}

// ----------------------- AUTO CABIN LIGHTS -----------------------
int getSmoothedLDR() {
  long total = 0;
  for (int i = 0; i < sampleSize; i++) {
    total += analogRead(ldrPin);
    delay(2);
  }
  return total / sampleSize;
}

void fadeTo(int targetBrightness, int ledPinNum) {
  if (targetBrightness > 255) targetBrightness = 255;
  if (targetBrightness < 0) targetBrightness = 0;
  
  int step = (targetBrightness > currentBrightness) ? 2 : -2;
  if (abs(targetBrightness - currentBrightness) < 3) {
    currentBrightness = targetBrightness;
  } else {
    currentBrightness += step;
  }
  analogWrite(ledPinNum, currentBrightness);
}

void autoCabinLights() {
  static unsigned long lastCabinCheck = 0;
  if (millis() - lastCabinCheck < 150) return;
  lastCabinCheck = millis();

  int ldrValue = getSmoothedLDR();
  int potValue = analogRead(potPin);
  int maxBrightness = map(potValue, 0, 4095, 30, 255);

  int target = (ldrValue > darknessThreshold) ? maxBrightness : 0;
  fadeTo(target, ledPin);
}

// ----------------------- RGB AMBIENT SYSTEM -----------------------
void clearAllRGB() {
  analogWrite(rgbGreenPin, 0);
  analogWrite(rgbRedPin, 0);
  analogWrite(rgbBluePin, 0);
}

void rgbAmbientSystem() {
  // Child lock check
  static bool lastLocked = false;
  int lockState = digitalRead(rgbLockPin);
  bool nowLocked = (lockState == LOW);
  
  if (nowLocked && !rgbLocked) {
    rgbLocked = true;
    lockedMode = rgbMode;
    int raw = analogRead(rgbPotPin);
    lockedBrightness = map(raw, 0, 4095, 40, 255);
    digitalWrite(rgbLockLedPin, LOW);
  } else if (!nowLocked && rgbLocked) {
    rgbLocked = false;
    digitalWrite(rgbLockLedPin, HIGH);
  }

  if (rgbLocked) {
    // Apply locked state
    if (lockedMode == 0) { analogWrite(rgbGreenPin, lockedBrightness*0.5); analogWrite(rgbBluePin, lockedBrightness*0.6); }
    else if (lockedMode == 1) { analogWrite(rgbRedPin, lockedBrightness); analogWrite(rgbBluePin, lockedBrightness*0.35); }
    else if (lockedMode == 2) { analogWrite(rgbRedPin, lockedBrightness); }
    else clearAllRGB();
    return;
  }

  // Button handling (single/double click)
  int buttonState = digitalRead(rgbButtonPin);
  if (lastButtonState == HIGH && buttonState == LOW) {
    unsigned long now = millis();
    if (now - lastClickTime < dblClickWindow) {
      rgbMode = -1; clearAllRGB();
    } else {
      rgbMode = (rgbMode + 1) % 4;  // -1,0,1,2 cycle
      clearAllRGB();
    }
    lastClickTime = now;
  }
  lastButtonState = buttonState;

  if (rgbMode == -1) return;

  // Brightness control
  int raw = analogRead(rgbPotPin);
  int baseLevel = map(raw, 0, 4095, 40, 255);
  clearAllRGB();

  unsigned long now = millis();
  
  // Mode 1: Lounge Cruise
  if (rgbMode == 0) {
    if (now - m1_lastToggle > 1250) {
      m1_blueOn = !m1_blueOn; m1_lastToggle = now;
    }
    if (m1_blueOn) {
      analogWrite(rgbGreenPin, baseLevel * 0.5);
      analogWrite(rgbBluePin, baseLevel * 0.6);
    }
  }
  // Mode 2: Sport Pulse
  else if (rgbMode == 1) {
    unsigned long pos = (now - m3_cycleStart) % 1000;
    int r = 0, b = 0;
    if (pos < 120 || (pos >= 170 && pos < 260)) r = baseLevel;
    else if (pos >= 260) {
      float phase = (pos - 260) / 740.0;
      b = int(baseLevel * (0.2 + 0.8 * (0.5 - 0.5 * cos(2 * 3.14159 * phase))));
    }
    analogWrite(rgbRedPin, r); analogWrite(rgbBluePin, b);
  }
  // Mode 3: Urgent Beacon  
  else if (rgbMode == 2) {
    if (now - m2_lastToggle > 180) {
      m2_redOn = !m2_redOn; m2_lastToggle = now;
    }
    if (m2_redOn) analogWrite(rgbRedPin, baseLevel);
  }
}
