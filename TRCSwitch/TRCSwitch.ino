// --- Blynk 2.0 Authentication & Configuration ---
#define BLYNK_TEMPLATE_ID "TMPL3pCZE2ivo"
#define BLYNK_TEMPLATE_NAME "TRC switch"
#define BLYNK_AUTH_TOKEN "SV6-MsCaVnhMx3XBKmUJZk40q8WUzfut"
#define BLYNK_PRINT Serial

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

// Your WiFi credentials.
char ssid[] = "Airtel 555G";
char password[] = "!dh@yam_oRu_kovil@2210$";

// Hardware Pin Configuration
const int relayPin = 23;    // GPIO pin for the relay
const int switchPin = 22;   // GPIO pin for the physical switch

// Global State Variables
int lastSwitchState;
unsigned long lastDebounceTime = 0;
unsigned long debounceDelay = 50;
bool isRelayOn = false;

// Create a timer object
BlynkTimer timer;

void setup() {
  Serial.begin(115200);

  // Pin setup
  pinMode(relayPin, OUTPUT);
  pinMode(switchPin, INPUT_PULLUP);
  digitalWrite(relayPin, LOW); // Ensure relay is off on startup
  lastSwitchState = digitalRead(switchPin);

  // Connect to Blynk Cloud
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, password);

  // Set up a timer to check the physical switch periodically
  timer.setInterval(100L, checkPhysicalSwitch);
}

// This function is called whenever the state of Virtual Pin V1 changes in the app
BLYNK_WRITE(V1) {
  // Get value from the app (0 or 1)
  int value = param.asInt();

  // Update relay state based on app command
  isRelayOn = (value == 1);
  digitalWrite(relayPin, isRelayOn);
  Serial.print("Relay state changed from app: ");
  Serial.println(isRelayOn ? "ON" : "OFF");
}

void checkPhysicalSwitch() {
  int currentSwitchState = digitalRead(switchPin);

  if (currentSwitchState != lastSwitchState) {
    lastDebounceTime = millis();
  }

  if ((millis() - lastDebounceTime) > debounceDelay) {
    if (currentSwitchState != digitalRead(switchPin)) {
         if(currentSwitchState != lastSwitchState){
            // The physical switch was toggled
            isRelayOn = !isRelayOn; // Invert the relay's state
            digitalWrite(relayPin, isRelayOn);

            // IMPORTANT: Update the Blynk app to reflect the new state
            Blynk.virtualWrite(V1, isRelayOn);

            Serial.print("Relay state changed from physical switch: ");
            Serial.println(isRelayOn ? "ON" : "OFF");
        }
    }
  }

  lastSwitchState = currentSwitchState;
}

void loop() {
  Blynk.run(); // Keeps the ESP32 connected to Blynk
  timer.run(); // Runs the functions scheduled by the timer
}
