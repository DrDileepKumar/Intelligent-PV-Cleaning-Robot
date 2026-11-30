// =====================================================
//  AUTONOMOUS SOLAR PANEL CLEANER (TESTING MODE)
//  Features: Auto-Start, Max Forward Speed, Slow Reverse, Servos OFF
// =====================================================

#include <ESP32Servo.h>
#include <DHT.h> 

// --- 1. PINS & SENSORS ---
const int plateCleanPin = 34; 
const int plateDustPin  = 35; 
const int servoCleanPin = 23; 
const int servoDustPin  = 12; 

#define DHTPIN 13       
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

Servo servoClean;
Servo servoDust;

// --- 2. DRIVE & ULTRASONIC PINS ---
const int frontTrig = 5;  const int frontEcho = 18;
const int backTrig  = 19; const int backEcho  = 21;

const int driveIN1 = 26;  const int driveIN2 = 27;  const int driveENA = 25;
const int driveIN3 = 14;  const int driveIN4 = 32;  const int driveENB = 33;

const int brushR1 = 4;  
const int brushR2 = 2;  
const int pumpR   = 22; 

// --- 3. LOGIC & SPEED CONFIG ---
const float THRESHOLD_DIFF = 2.0; 
const float MAX_SAFE_TEMP = 45.0; 

// 🚨 SPEED SETTINGS 🚨
const int FWD_SPEED = 255; // Maximum Forward Speed
const int REV_SPEED = 130; // Slow Reverse Speed
const float EDGE_LIMIT = 18.0; 

int cycleStep = 0; 
bool movingForward = true;

unsigned long lastLogTime = 0;
unsigned long lastRefCleanTime = 0;
const unsigned long REF_CLEAN_INTERVAL = 30000; 

int edgeVerifications = 0; 

void setup() {
  Serial.begin(115200);

  servoClean.attach(servoCleanPin);
  servoDust.attach(servoDustPin);
  
  servoClean.write(10);
  servoDust.write(170);
  
  dht.begin(); 

  pinMode(brushR1, OUTPUT); digitalWrite(brushR1, HIGH);
  pinMode(brushR2, OUTPUT); digitalWrite(brushR2, HIGH);
  pinMode(pumpR, OUTPUT);   digitalWrite(pumpR, HIGH);

  pinMode(frontTrig, OUTPUT); pinMode(frontEcho, INPUT);
  pinMode(backTrig, OUTPUT);  pinMode(backEcho, INPUT);
  
  pinMode(driveIN1, OUTPUT);  pinMode(driveIN2, OUTPUT);
  pinMode(driveIN3, OUTPUT);  pinMode(driveIN4, OUTPUT);
  ledcAttach(driveENA, 10000, 8);
  ledcAttach(driveENB, 10000, 8);

  Serial.println("System Initialized (TEST MODE - AUTO START & SERVOS OFF)...");
  delay(3000); 

  Serial.println("Time(Sec),V_Clean,V_Dust,Difference,Temp_C,Humidity,Robot_Running");
}

void loop() {
  
  // ===================================================
  // BLOCK A: SMART TRIGGER & LOGGING (Every 1 Sec)
  // ===================================================
  if (millis() - lastLogTime >= 1000) { 
    
    float vClean = (analogRead(plateCleanPin) / 4095.0) * 3.3 * 2.0;
    float vDust  = (analogRead(plateDustPin) / 4095.0) * 3.3 * 2.0;
    float diff = vClean - vDust;
    if (diff < 0) diff = 0;

    static float lastTemp = 0.0;
    static float lastHum = 0.0;
    
    if (cycleStep == 0) {
      lastTemp = dht.readTemperature();
      lastHum = dht.readHumidity();
      if (isnan(lastTemp)) lastTemp = 0.0; 
      if (isnan(lastHum)) lastHum = 0.0;
    }

    // ===================================================
    // 🚨 TRIGGER CONDITIONS & SERVOS BYPASSED 🚨
    // ===================================================
    if (cycleStep == 0) {
      Serial.println("Event: AUTO-START. Bypassing Sensors. Starting Cycle Step 1.");
      printData(vClean, vDust, diff, lastTemp, lastHum, true); 
      
      // 🚨 SERVO OFF KI GAYI HAI 🚨
      // cleanDustyPlate(); 
      
      cycleStep = 1; 
      moveForward();
      
    } else {
       printData(vClean, vDust, diff, lastTemp, lastHum, (cycleStep > 0)); 
    }
    
    yield(); 
    lastLogTime = millis();
  }

  // ===================================================
  // BLOCK B: SWEEP & RETURN (ANTI-VIBRATION LOGIC)
  // ===================================================
  static unsigned long reverseStartTime = 0; 

  if (cycleStep > 0) {
    
    // STEP 1: Forward (Front Sensor)
    if (cycleStep == 1) {
      float f = getFastDist(frontTrig, frontEcho);
      if (f > EDGE_LIMIT && f < 500.0) { 
        Serial.println("!!! FRONT EDGE DETECTED: Braking !!!");
        stopMainRobot(); 
        delay(1000); 
        
        Serial.println("Action: Starting Reverse (Step 2)");
        cycleStep = 2;
        edgeVerifications = 0; 
        moveBackward(); 
        reverseStartTime = millis(); 
      }
    } 
    // STEP 2: Reverse (Back Sensor with Blind Time)
    else if (cycleStep == 2) {
      if (millis() - reverseStartTime > 2000) {
        float b = getFastDist(backTrig, backEcho);
        
        // 🚨 DEBUG: Back Sensor ki reading Serial Monitor par dekhein
        Serial.print("Back Dist: "); 
        Serial.println(b);

        if (b > EDGE_LIMIT && b < 500.0) { 
          edgeVerifications++; 
          if (edgeVerifications >= 2) { 
            Serial.println("!!! BACK EDGE VERIFIED: Cycle Complete. Stopping. !!!");
            stopMainRobot();
            cycleStep = 0; 
          }
        } else {
          // edgeVerifications = 0; // Strict reset off taake noise issue na kare
        }
      }
    }
    delay(5); 
  } // <-- MISSING BRACKET FIXED HERE

  // ===================================================
  // BLOCK C: REFERENCE PLATE CLEANING (DISABLED)
  // ===================================================
  // 🚨 REFERENCE SERVO OFF KI GAYI HAI 🚨
  /*
  if (millis() - lastRefCleanTime > REF_CLEAN_INTERVAL && cycleStep == 0) {
    cleanReferencePlate();
    lastRefCleanTime = millis();
  }
  */
}

// =====================================================
//  CORE FUNCTIONS
// =====================================================

void stopMainRobot() {
  digitalWrite(driveIN1, LOW); digitalWrite(driveIN2, LOW);
  digitalWrite(driveIN3, LOW); digitalWrite(driveIN4, LOW);
  ledcWrite(driveENA, 0); ledcWrite(driveENB, 0);

  digitalWrite(brushR1, HIGH); digitalWrite(brushR2, HIGH); 
  digitalWrite(pumpR, HIGH);
}

void moveForward() {
  movingForward = true;
  digitalWrite(brushR1, HIGH); digitalWrite(brushR2, HIGH); delay(50); 
  
  digitalWrite(driveIN1, HIGH); digitalWrite(driveIN2, LOW);
  digitalWrite(driveIN3, HIGH); digitalWrite(driveIN4, LOW);
  
  for (int s = 80; s <= FWD_SPEED; s += 10) {
    ledcWrite(driveENA, s);   
    ledcWrite(driveENB, s);
    delay(15); 
  }
  
  digitalWrite(brushR1, LOW); digitalWrite(brushR2, HIGH);
  digitalWrite(pumpR, LOW); 
}

void moveBackward() {
  movingForward = false;
  digitalWrite(brushR1, HIGH); digitalWrite(brushR2, HIGH); delay(50); 
  
  digitalWrite(driveIN1, LOW); digitalWrite(driveIN2, HIGH);
  digitalWrite(driveIN3, LOW); digitalWrite(driveIN4, HIGH);
  
  for (int s = 80; s <= REV_SPEED; s += 10) {
    ledcWrite(driveENA, s);  
    ledcWrite(driveENB, s);
    delay(15); 
  }
  
  digitalWrite(brushR1, HIGH); digitalWrite(brushR2, LOW); 
  digitalWrite(pumpR, HIGH); 
}

float getFastDist(int trig, int echo) {
  digitalWrite(trig, LOW); delayMicroseconds(2);
  digitalWrite(trig, HIGH); delayMicroseconds(10);
  digitalWrite(trig, LOW);
  long duration = pulseIn(echo, HIGH, 10000); 
  if (duration <= 0) return 999.0;
  return (duration * 0.0343) / 2.0; 
}

void printData(float vC, float vD, float diff, float temp, float hum, bool running) {
  Serial.print(millis() / 1000); Serial.print(",");
  Serial.print(vC, 2); Serial.print(",");
  Serial.print(vD, 2); Serial.print(",");
  Serial.print(diff, 2); Serial.print(",");
  Serial.print(temp, 1); Serial.print(",");
  Serial.print(hum, 1); Serial.print(",");
  Serial.println(running ? "1" : "0");
}

void cleanReferencePlate() {
  Serial.println("Action: Wiping Reference Plate (D23) - SLOW MODE..."); 
  for(int i = 0; i < 2; i++) {
    for (int pos = 10; pos <= 120; pos += 2) {
      servoClean.write(pos);
      delay(15); 
    }
    delay(200);
    for (int pos = 120; pos >= 10; pos -= 2) {
      servoClean.write(pos);
      delay(15);
    }
    delay(200);
  }
}

void cleanDustyPlate() {
  Serial.println("Action: Wiping Sensor Plate (D12) - SLOW MODE..."); 
  for(int i = 0; i < 2; i++) {
    for (int pos = 170; pos >= 60; pos -= 2) {
      servoDust.write(pos);
      delay(15);
    }
    delay(200);
    for (int pos = 60; pos <= 170; pos += 2) {
      servoDust.write(pos);
      delay(15);
    }
    delay(200);
  }
}