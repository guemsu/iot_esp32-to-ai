// AHT20-only sketch for ESP32 using SDA=21, SCL=22
// - Initializes I2C on pins 21 (SDA) and 22 (SCL)
// - Uses Adafruit_AHTX0 to read humidity and temperature
// - Prints values to Serial every POLL_MS milliseconds

#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_AHTX0.h>
// #include <ESP32Servo.h>

const int SDA_PIN = 21;
const int SCL_PIN = 22;
const unsigned long POLL_MS = 2000; // 2 seconds

// Servo motor configuration (commented out)
// const int SERVO_PIN = 13;           // GPIO pin for servo PWM control
// const float TEMP_THRESHOLD = 25.0;  // Temperature threshold (°C) - servo activates above this
// const float HUMIDITY_THRESHOLD = 60.0; // Humidity threshold (%) - servo activates above this
// const int SERVO_ANGLE_OFF = 0;      // Servo angle when condition not met (degrees)
// const int SERVO_ANGLE_ON = 90;      // Servo angle when condition is met (degrees)

Adafruit_AHTX0 aht;
bool aht_present = false;

// Servo object (commented out)
// Servo servo;

void setup() {
  Serial.begin(115200);
  // small delay for Serial availability
  delay(50);
  Serial.println();
  Serial.println("ESP32 AHT20 monitor starting (SDA=21, SCL=22)");

  // Initialize I2C on specified pins
  Wire.begin(SDA_PIN, SCL_PIN);
  delay(50);

  // Try to initialize AHT20
  aht_present = aht.begin();
  if (!aht_present) {
    Serial.println("Failed to find AHT20 sensor. Check wiring and address.");
  } else {
    Serial.println("AHT20 initialized successfully.");
  }

  // Initialize servo motor (commented out)
  // pinMode(SERVO_PIN, OUTPUT);
  // Serial.print("Servo motor configured on GPIO ");
  // Serial.println(SERVO_PIN);
  // Serial.print("Temperature threshold: ");
  // Serial.print(TEMP_THRESHOLD);
  // Serial.println(" C");
  // Serial.print("Humidity threshold: ");
  // Serial.print(HUMIDITY_THRESHOLD);
  // Serial.println(" %");
}

void loop() {
  if (aht_present) {
    sensors_event_t humidity, temp;
    // getEvent fills both humidity and temperature events
    aht.getEvent(&humidity, &temp);

    // Print nicely formatted output (Text format)
    Serial.print("AHT20 Humidity: ");
    Serial.print(humidity.relative_humidity, 1);
    Serial.print(" %\tAHT20 Temperature: ");
    Serial.print(temp.temperature, 1);
    Serial.println(" C");

    // Servo control logic (commented out)
    // Check temperature and humidity thresholds to control servo
    // bool activate_servo = false;
    // if (temp.temperature >= TEMP_THRESHOLD || humidity.relative_humidity >= HUMIDITY_THRESHOLD) {
    //   activate_servo = true;
    // }
    //
    // Control servo based on threshold conditions
    // if (activate_servo) {
    //   // Activate servo (set to ON angle)
    //   int servo_angle = SERVO_ANGLE_ON;
    //   // PWM duty cycle: 0° = 25, 90° = 75, 180° = 125 (for 8-bit, range 0-255)
    //   int pwm_duty = 25 + (servo_angle * 100 / 180);
    //   analogWrite(SERVO_PIN, pwm_duty);
    //   Serial.print(" >> SERVO ON (Angle: ");
    //   Serial.print(servo_angle);
    //   Serial.println(" degrees)");
    // } else {
    //   // Deactivate servo (set to OFF angle)
    //   int servo_angle = SERVO_ANGLE_OFF;
    //   int pwm_duty = 25 + (servo_angle * 100 / 180);
    //   analogWrite(SERVO_PIN, pwm_duty);
    // }

    // Optional: Output as JSON format (uncomment to use) 제이슨코드 출력부
    // Serial.print("{\"humidity\":");
    // Serial.print(humidity.relative_humidity, 1);
    // Serial.print(",\"temperature\":");
    // Serial.print(temp.temperature, 1);
    // Serial.println("}");
  } else {
    Serial.println("AHT20 not available. Retrying init...");
    // Try re-initializing occasionally
    aht_present = aht.begin();
    if (aht_present) Serial.println("AHT20 initialized successfully.");
  }

  delay(POLL_MS);
}
