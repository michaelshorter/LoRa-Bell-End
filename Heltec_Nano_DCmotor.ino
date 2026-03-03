/*
LoRa → Arduino Nano ESP32
Spin DC motor for 1 second when message "yes" is received
*/

HardwareSerial HeltecSerial(1);  // Use UART1

const int LED_PIN = 13;

// L298N Motor B pins
const int MOTOR_IN3 = 6;   // Direction pin 1
const int MOTOR_IN4 = 7;   // Direction pin 2
const int MOTOR_ENB = 9;   // Enable/Speed pin (must be PWM capable)

void setup() {
  Serial.begin(115200);

  // UART1: RX = 4, TX = 5 - back to 9600 to match Heltec
  HeltecSerial.begin(115200, SERIAL_8N1, 4, 5);

  pinMode(LED_PIN, OUTPUT);
  pinMode(MOTOR_IN3, OUTPUT);
  pinMode(MOTOR_IN4, OUTPUT);
  pinMode(MOTOR_ENB, OUTPUT);
  
  // Stop motor initially
  digitalWrite(MOTOR_IN3, LOW);
  digitalWrite(MOTOR_IN4, LOW);
  digitalWrite(MOTOR_ENB, LOW);

  Serial.println("=== LoRa Motor trigger ready ===");
  Serial.println("Listening at 9600 baud...");
}

void loop() {

  while (HeltecSerial.available()) {
    String msg = HeltecSerial.readStringUntil('\n');
    msg.trim();

    if (msg.length() > 0) {

      // Flash LED feedback
      digitalWrite(LED_PIN, HIGH);
      delay(200);
      digitalWrite(LED_PIN, LOW);

      Serial.print("Received: '");
      Serial.print(msg);
      Serial.print("' (length: ");
      Serial.print(msg.length());
      Serial.println(")");
      
      // Print each character as decimal for debugging
      Serial.print("Bytes: ");
      for (int i = 0; i < msg.length(); i++) {
        Serial.print((int)msg.charAt(i));
        Serial.print(" ");
      }
      Serial.println();

      // ⭐ Motor trigger - check if message CONTAINS "yes"
      String msgLower = msg;
      msgLower.toLowerCase();
      
      if (msgLower.indexOf("yes") >= 0) {
        Serial.println("*** MOTOR TRIGGERED! ***");

        // Spin motor forward for 1 second
        digitalWrite(MOTOR_IN3, HIGH);  // Forward direction
        digitalWrite(MOTOR_IN4, LOW);
        analogWrite(MOTOR_ENB, 255);    // Full speed (0-255)
        
        delay(1500);
        
        // Stop motor
        digitalWrite(MOTOR_IN3, LOW);
        digitalWrite(MOTOR_IN4, LOW);
        digitalWrite(MOTOR_ENB, LOW);
        
        Serial.println("Motor stopped");
      } else {
        Serial.println("No match found");
      }
    }
  }
}