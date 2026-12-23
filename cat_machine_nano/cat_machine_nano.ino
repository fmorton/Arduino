#include <Bounce2.h>
#include <Servo.h>

const bool DEBUGGING = false;
const bool ARCADE_BUTTON = false;

// pin assignments
const uint8_t MOTION_DETECTOR_1_PIN = 2;   // hc-sr502 pir output
const uint8_t MOTION_DETECTOR_2_PIN = 7;   // hc-sr502 pir output
const uint8_t BUTTON_PIN            = 3;   // toggle switch (active low)
const uint8_t BUTTON_LED_PIN        = 4;   // button status led (active low)
const uint8_t LED_PIN               = 13;  // built-in status led
const uint8_t SERVO_1_PIN           = 5;
const uint8_t SERVO_2_PIN           = 10;

// servo calibration & geometry
const int SERVO_IDLE_ANGLE          = 90;  // resting center angle
const int SERVO_IDLE_ANGLE_DELAY    = 200; // delay for resting positioning
const int SERVO_SWING_DEGREES_MIN   = 10;  // +/- degrees from idle during swing
const int SERVO_SWING_DEGREES_MAX   = 30;  // +/- degrees from idle during swing
const int SERVO_SWING_COUNT_MIN     = 3;   // minimum number of back-and-forth cycles
const int SERVO_SWING_COUNT_MAX     = 7;   // maximum number of back-and-forth cycles

// timing constants (milliseconds)
const unsigned long MOTION_WARMUP                  = 30000;
const unsigned long MOTION_DELAY                   = 250;
const unsigned long QUIET_DELAY                    = 1000;
const unsigned long QUIET_NOT_DELAY                = 100;
const unsigned long QUIET_PERIOD                   = 10000;
const unsigned long SERVO_NOISE_DELAY_AFTER_MOTION = 3000;
const unsigned long SERVO_BETWEEN_DELAY_MIN        = 200;    // delay between moving servos
const unsigned long SERVO_BETWEEN_DELAY_MAX        = 400;    // delay between moving servos
const unsigned long CHECK_BUTTON_INACTIVE_DELAY    = 1000;   // delay checking button if inactive

// hardware & state objects
Bounce2::Button button = Bounce2::Button();
Servo servo_1;
Servo servo_2;

bool catMachineActive = false;
unsigned long quietStart = millis();
bool quiet = false;

void setup() {
  pinMode(MOTION_DETECTOR_1_PIN, INPUT);
  pinMode(MOTION_DETECTOR_2_PIN, INPUT);
  pinMode(BUTTON_LED_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);

  button.attach(BUTTON_PIN, INPUT_PULLUP);
  button.interval(50);
  button.setPressedState(LOW);

  Serial.begin(115200);
  delay(1000);

  digitalWrite(LED_PIN, HIGH);

  printStatus("Initializing sensor");
  delay(MOTION_WARMUP);
  printStatus("Sensor ready");

  digitalWrite(LED_PIN, LOW);

  clearMotionDetector();
}

void loop() {
  checkButtonState();

  if (catMachineActive) {
    if (quiet && millis() - quietStart >= QUIET_PERIOD) quiet = false;

    if (quiet) {
      printStatus("Cat Machine Is Quiet");
      delay(QUIET_DELAY);
    } else {
      checkForMotion();
      delay(QUIET_NOT_DELAY);
    }
  }
}

void checkForMotion() {
  int motionDetected_1 = digitalRead(MOTION_DETECTOR_1_PIN);
  int motionDetected_2 = digitalRead(MOTION_DETECTOR_2_PIN);

  if ((motionDetected_1 == HIGH)  || (motionDetected_2 == HIGH)) {
    digitalWrite(LED_PIN, HIGH);
    printStatus("Motion Detected");

    servoNoise();

    quiet = true;
    quietStart = millis();

    digitalWrite(LED_PIN, LOW);
    clearMotionDetector();
  } else {
    digitalWrite(LED_PIN, LOW);
    printStatus("Motion NOT detected");
  }

  delay(MOTION_DELAY);
}

void checkButtonState() {
  button.update();

  if (ARCADE_BUTTON) {
    if (button.fell()) {
      catMachineActive = !catMachineActive;
    }
  } else {
    catMachineActive = (button.read() == LOW);
  }

  if (catMachineActive) {
    digitalWrite(BUTTON_LED_PIN, LOW);
  } else {
    digitalWrite(BUTTON_LED_PIN, HIGH);
    printStatus("Cat Machine Is Off");

    delay(CHECK_BUTTON_INACTIVE_DELAY);
  }
}

void servoNoise() {
  delay(SERVO_NOISE_DELAY_AFTER_MOTION);

  servo_1.attach(SERVO_1_PIN);
  servo_2.attach(SERVO_2_PIN);

  Servo* servos[] = { &servo_1, &servo_2 };

  int angle_swing = random(SERVO_SWING_DEGREES_MIN, SERVO_SWING_DEGREES_MAX);

  int angles[] = { SERVO_IDLE_ANGLE + angle_swing, SERVO_IDLE_ANGLE - angle_swing };

  for (int count = 0; count < random(SERVO_SWING_COUNT_MIN, SERVO_SWING_COUNT_MAX); count++) {
    for (Servo* servo : servos ) {
      for (int angle : angles) {
        printStatus("Moving Servo " + String(count) + " " + String(angle));
        servo->write(angle);

        delay(random(SERVO_BETWEEN_DELAY_MIN, SERVO_BETWEEN_DELAY_MAX));
      }
    }
  }

  servo_1.write(SERVO_IDLE_ANGLE);
  servo_2.write(SERVO_IDLE_ANGLE);
  
  delay(SERVO_IDLE_ANGLE_DELAY);
  
  servo_1.detach();
  servo_2.detach();
}

void clearMotionDetector() {
  while ((digitalRead(MOTION_DETECTOR_1_PIN) == HIGH) || (digitalRead(MOTION_DETECTOR_2_PIN))) {
    printStatus("Waiting");
    delay(1000);
  }
}

void printStatus(String s) {
  if (DEBUGGING) {
    Serial.println(s + " " + String(millis()));
  }
}
