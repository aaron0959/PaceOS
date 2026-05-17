#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_Sensor.h>
#include <Wire.h>

//function properties

void showSplash();
void trackMovement();
void simulateAppInput();
void refreshUI();
void finishSet();


// Screen specs
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define MOCK_REP_BTN 4
unsigned long lastRepTime = 0;
const unsigned long REP_COOLDOWN = 600;
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

Adafruit_MPU6050 mpu;

// PaceOS State Variables
int currentReps = 0;
int targetReps = 0; 
bool isWorkoutRunning = false;

void setup() {
  Serial.begin(115200);
  pinMode(MOCK_REP_BTN, INPUT_PULLUP);


  // initialise Hardware
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    for(;;); // Halt if screen is missing
  }
  
  mpu.begin();

  // PaceOS Boot Sequence
  showSplash();
  delay(2000); 
  
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(20, 25);
  display.println("PaceOS: Ready");
  display.setCursor(20, 35);
  display.println("Waiting for App...");
  display.display();
}

void loop() {
  //checks if target set
  if (targetReps == 0) {
    //simulating input as not yet desgined the mobile app to accompany this
    simulateAppInput(); 
  }

  if (isWorkoutRunning) {
    trackMovement();
  }
}

void showSplash() {
  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(WHITE);
  display.setCursor(35, 15);
  display.println("PACE");
  display.setTextSize(1);
  display.setCursor(45, 40);
  display.println("OS v1.0");
  display.display();
}

bool lastButtonState = HIGH;
bool lastIMUState = false;

//function setups

void trackMovement() {

  static unsigned long lastRepTime = 0;
  static bool lastButtonState = HIGH;
  static bool lastIMUState = false;

  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);

  bool currentButtonState = digitalRead(MOCK_REP_BTN);
  bool currentIMUState = (a.acceleration.z > 15);

  bool buttonJustPressed = (currentButtonState == LOW && lastButtonState == HIGH);
  bool imuJustSpiked = (currentIMUState == true && lastIMUState == false);

  if (buttonJustPressed || imuJustSpiked){
    if (millis() - lastRepTime > REP_COOLDOWN){
      currentReps++;
      refreshUI();
      lastRepTime = millis();
    }
  }

  lastButtonState = currentButtonState;
  lastIMUState =currentIMUState;

  if (currentReps >= targetReps) {
    finishSet();
  }
}


void simulateAppInput() {
  
  delay(3000);
  targetReps = 10;
  isWorkoutRunning = true;
  refreshUI();
}

void refreshUI() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print("WORKOUT ACTIVE");
  
  display.setCursor(0, 20);
  display.setTextSize(2);
  display.print("REPS: "); 
  display.print(currentReps);
  display.print("/");
  display.println(targetReps);
  display.display();
}

void finishSet() {
  isWorkoutRunning = false;
  display.clearDisplay();
  display.setCursor(15, 20);
  display.setTextSize(2);
  display.println("SET DONE!");
  display.setTextSize(1);
  display.setCursor(15, 45);
  display.println("Syncing to App...");
  display.display();
  
  // Reset for next set
  targetReps = 0;
  currentReps = 0;
}