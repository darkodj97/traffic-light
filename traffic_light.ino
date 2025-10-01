const unsigned long CAR_DELAY_BEFORE_SEQUENCE = 3000; 
const int           CAR_GREEN_BLINK_LAST_SEC  = 3;    
const int           PED_COUNTDOWN_START       = 8;    
const int           PED_GREEN_BLINK_LAST_SEC  = 3;    

const unsigned long CAR_YELLOW_MS             = 2000; 
const unsigned long ALL_RED_BEFORE_PED_MS     = 2000; 
const unsigned long ALL_RED_BEFORE_CAR_MS     = 2000; 
const unsigned long CAR_RED_YELLOW_MS         = 2000; 

// Traffic light pins
const int carRed    = 2;
const int carYellow = 3;
const int carGreen  = 4;
const int pedRed    = 5;
const int pedGreen  = 6;
const int buttonPin = 7;

// 7-seg-display pins
const int segA  = 10;
const int segB  = 11;
const int segC  = 9;  
const int segD  = 13;
const int segE  = A0;
const int segF  = A1; 
const int segG  = A2; 
const int segDP = A3; 

bool COMMON_ANODE = false; 

void setCars(bool R, bool Y, bool G) {
  digitalWrite(carRed,   R ? HIGH : LOW);
  digitalWrite(carYellow,Y ? HIGH : LOW);
  digitalWrite(carGreen, G ? HIGH : LOW);
}
void setPeds(bool R, bool G) {
  digitalWrite(pedRed,   R ? HIGH : LOW);
  digitalWrite(pedGreen, G ? HIGH : LOW);
}

// 7-seg-display controls
void segWrite(int pin, bool on) {
  if (COMMON_ANODE) digitalWrite(pin, on ? LOW : HIGH);
  else              digitalWrite(pin, on ? HIGH : LOW);
}
void clearDisplay() {
  segWrite(segA,false); segWrite(segB,false); segWrite(segC,false); segWrite(segD,false);
  segWrite(segE,false); segWrite(segF,false); segWrite(segG,false); segWrite(segDP,false);
}
void showSegments(bool A,bool B,bool C,bool D,bool E,bool F,bool G) {
  segWrite(segA,A); segWrite(segB,B); segWrite(segC,C);
  segWrite(segD,D); segWrite(segE,E); segWrite(segF,F);
  segWrite(segG,G);
}
void showDigit(int d) {
  switch (d) {
    case 0: showSegments(1,1,1,1,1,1,0); break;
    case 1: showSegments(0,1,1,0,0,0,0); break;
    case 2: showSegments(1,1,0,1,1,0,1); break;
    case 3: showSegments(1,1,1,1,0,0,1); break;
    case 4: showSegments(0,1,1,0,0,1,1); break;
    case 5: showSegments(1,0,1,1,0,1,1); break;
    case 6: showSegments(1,0,1,1,1,1,1); break;
    case 7: showSegments(1,1,1,0,0,0,0); break;
    case 8: showSegments(1,1,1,1,1,1,1); break;
    case 9: showSegments(1,1,1,1,0,1,1); break;
    default: clearDisplay(); break;
  }
}

void blinkPinOneSecond_500_500(int pin) {
  digitalWrite(pin, HIGH); delay(500);
  digitalWrite(pin, LOW);  delay(500);
}

void countdownUntilPedGreen() {
  int sec_delay   = CAR_DELAY_BEFORE_SEQUENCE / 1000;
  int sec_blink   = CAR_GREEN_BLINK_LAST_SEC;                    
  int sec_yellow  = CAR_YELLOW_MS / 1000;
  int sec_allred  = ALL_RED_BEFORE_PED_MS / 1000;

  int totalWait = sec_delay + sec_blink + sec_yellow + sec_allred;

  for (int i = 0; i < sec_delay; i++) {
    showDigit(totalWait--);           
    setCars(false,false,true);        
    delay(1000);
  }

  for (int i = 0; i < sec_blink; i++) {
    showDigit(totalWait--);
    blinkPinOneSecond_500_500(carGreen);
  }

  setCars(false,true,false);
  for (int i = 0; i < sec_yellow; i++) {
    showDigit(totalWait--);
    delay(1000);
  }

  setCars(true,false,false);
  setPeds(true,false);
  for (int i = 0; i < sec_allred; i++) {
    showDigit(totalWait--);
    delay(1000);
  }

  showDigit(0);
  delay(200);
  clearDisplay();
}

void pedestrianCountdown_8_to_0() {
  for (int val = PED_COUNTDOWN_START; val >= 0; val--) {
    showDigit(val);
    if (val < PED_GREEN_BLINK_LAST_SEC) {
      blinkPinOneSecond_500_500(pedGreen);
    } else {
      digitalWrite(pedGreen, HIGH);
      delay(1000);
    }
  }
  clearDisplay();
}

void setup() {
  pinMode(carRed, OUTPUT);
  pinMode(carYellow, OUTPUT);
  pinMode(carGreen, OUTPUT);
  pinMode(pedRed, OUTPUT);
  pinMode(pedGreen, OUTPUT);
  pinMode(buttonPin, INPUT_PULLUP);

  pinMode(segA, OUTPUT); pinMode(segB, OUTPUT); pinMode(segC, OUTPUT); pinMode(segD, OUTPUT);
  pinMode(segE, OUTPUT); pinMode(segF, OUTPUT); pinMode(segG, OUTPUT); pinMode(segDP, OUTPUT);
  clearDisplay();

  setCars(false, false, true); 
  setPeds(true,  false);       
}

void loop() {
  if (digitalRead(buttonPin) == LOW) {
    delay(30);
    if (digitalRead(buttonPin) == LOW) {
      countdownUntilPedGreen();

      setPeds(false, true);
      pedestrianCountdown_8_to_0();

      setPeds(true, false);

      setCars(true, false, false);
      delay(ALL_RED_BEFORE_CAR_MS);

      setCars(true, true, false);
      delay(CAR_RED_YELLOW_MS);

      setCars(false, false, true);
      setPeds(true,  false);

      while (digitalRead(buttonPin) == LOW) { delay(10); }
      delay(50);
    }
  }
}
