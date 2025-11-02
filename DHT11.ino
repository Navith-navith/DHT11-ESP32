#include <DHT.h>

#define DHT_PIN 15
#define DHT_TYPE DHT11

DHT dht(DHT_PIN, DHT_TYPE);

void setup() {
  Serial.begin(115200);
  Serial.println("ESP32 with DHT11");
  
  dht.begin();
  delay(1000); 
}

void loop() {
  delay(2500); // DHT11 max sampling rate is 1Hz (1 reading per second)
  
  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature(); // Celsius
  float heatIndex = dht.computeHeatIndex(temperature, humidity, false);

  // Check if readings are valid
  if (isnan(humidity) || isnan(temperature)) {
    Serial.println("Error: Could not read sensor data");
    return;
  }

  Serial.println("=== DHT11 Readings ===");
  Serial.print("Humidity: ");
  Serial.print(humidity);
  Serial.println(" %");
  
  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println(" °C");
  
  Serial.print("Feels like: ");
  Serial.print(heatIndex);
  Serial.println(" °C");
  
  Serial.println();
}