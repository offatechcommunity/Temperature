/*
 * Digital Temperature Sensor Module Test
 * Tests temperature reading (assuming LM35 or similar analog sensor)
 * 
 * Connections:
 * Temperature Sensor VCC -> 5V
 * Temperature Sensor GND -> GND
 * Temperature Sensor Signal -> Pin A0
 */

#define TEMP_SENSOR A0
#define LED_PIN 13

float temperature = 0.0;
float minTemp = 999.0;
float maxTemp = -999.0;
int readingCount = 0;

void setup() {
  Serial.begin(9600);
  Serial.println("Temperature Sensor Test Starting...");
  
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);
  
  Serial.println("Reading temperature every 2 seconds...");
  Serial.println("Temperature | Min | Max | Count");
  Serial.println("--------------------------------");
}

void loop() {
  // Read analog value from temperature sensor
  int analogReading = analogRead(TEMP_SENSOR);
  
  // Convert to voltage (0-5V range)
  float voltage = analogReading * (5.0 / 1023.0);
  
  // Convert to temperature (assuming LM35: 10mV per degree Celsius)
  temperature = voltage * 100.0;
  
  // Alternative calculation for different sensors (TMP36)
  // temperature = (voltage - 0.5) * 100.0;
  
  readingCount++;
  
  // Update min/max values
  if (temperature < minTemp) {
    minTemp = temperature;
  }
  if (temperature > maxTemp) {
    maxTemp = temperature;
  }
  
  // Display readings
  Serial.print("    ");
  Serial.print(temperature, 1);
  Serial.print("°C   |  ");
  Serial.print(minTemp, 1);
  Serial.print(" |  ");
  Serial.print(maxTemp, 1);
  Serial.print(" |  ");
  Serial.println(readingCount);
  
  // LED feedback based on temperature
  digitalWrite(LED_PIN, HIGH);
  
  if (temperature < 20.0) {
    Serial.println("   Status: COLD");
    // Slow blink for cold
    delay(1000);
    digitalWrite(LED_PIN, LOW);
    delay(1000);
  } else if (temperature < 30.0) {
    Serial.println("   Status: NORMAL");
    // Medium blink for normal
    delay(500);
    digitalWrite(LED_PIN, LOW);
    delay(1500);
  } else {
    Serial.println("   Status: HOT");
    // Fast blink for hot
    delay(200);
    digitalWrite(LED_PIN, LOW);
    delay(200);
    digitalWrite(LED_PIN, HIGH);
    delay(200);
    digitalWrite(LED_PIN, LOW);
    delay(1400);
  }
  
  // Reset statistics every 50 readings
  if (readingCount >= 50) {
    Serial.println("*** Statistics Reset ***");
    readingCount = 0;
    minTemp = 999.0;
    maxTemp = -999.0;
    
    // Reset indication
    for(int i = 0; i < 3; i++) {
      digitalWrite(LED_PIN, HIGH);
      delay(300);
      digitalWrite(LED_PIN, LOW);
      delay(300);
    }
  }
}