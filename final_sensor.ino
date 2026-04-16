#include <HTTPClient.h>
#include <WiFi.h>
#include "DHT.h"
// Define GPIO pins
#define LED_PIN 23  // Pin to control LED (GPIO 23)
#define VO_PIN 34   // Analog output from sensor (GPIO 34)
#define DHTPIN 32     // Digital pin connected to the DHT sensor

//#define DHTTYPE DHT11   // DHT 11
#define DHTTYPE DHT22   // DHT 22  (AM2302), AM2321
//#define DHTTYPE DHT21   // DHT 21 (AM2301)

// Initialize DHT sensor.
DHT dht(32, DHT22);

const char* ssid = "Fan_Server";
const char* password = "harsh123";

const char* tempRoute = "http://192.168.4.1:8080/temperature?newTemp=";

  // This is the client who will have the temp sensor connected to it
  // This will get the temp data which will then be sent to connected server

// Connected client will send temp data after 5 sec
int dataInterval = 5;

float GetTemperature(){

  // Get this temp value from the temp sensor here
  return 43.32;
}

void setup() {
  Serial.begin(9600);  // Initialize serial communication
  pinMode(LED_PIN, OUTPUT);  // Set LED pin as output
  
  Serial.println(F("DHT22 test!"));
  dht.begin();

  //

}

void loop() {
  digitalWrite(LED_PIN, LOW);  // Turn LED on
  delayMicroseconds(280);      // Wait 280 microseconds
  int sensorValue = analogRead(VO_PIN);  // Read the analog value
  digitalWrite(LED_PIN, HIGH); // Turn LED off

  //dht
  delay(2000);

  // Reading temperature or humidity takes about 250 milliseconds!
  // Sensor readings may also be up to 2 seconds 'old' (its a very slow sensor)
  float h = dht.readHumidity();
  // Read temperature as Celsius (the default)
  float t = dht.readTemperature();
  // Read temperature as Fahrenheit (isFahrenheit = true)
  float f = dht.readTemperature(true);

  // Check if any reads failed and exit early (to try again).
 //

  // Compute heat index in Fahrenheit (the default)
  float hif = dht.computeHeatIndex(f, h);
  // Compute heat index in Celsius (isFahreheit = false)
  float hic = dht.computeHeatIndex(t, h, false);

  Serial.print(F("Humidity: "));
  Serial.print(h);
  Serial.print(F("%  Temperature: "));
  Serial.print(t);
  Serial.print(F("°C "));
  Serial.print(f);
  Serial.print(F("°F  Heat index: "));
  Serial.print(hic);
  Serial.print(F("°C "));
  Serial.print(hif);
  Serial.println(F("°F"));

  // Convert analog value to dust concentration (based on sensor datasheet)
  float voltage = sensorValue * (3.3 / 4095.0);  // ESP32 is 12-bit ADC (3.3V)
  float dustDensity = 0.17 * voltage - 0.1; // Formula from datasheet

  Serial.print("Dust Density: ");
  Serial.print(dustDensity);
  Serial.println(" mg/m3");

  delay(5000);  // Wait 1 second before next reading

      if(WiFi.status() == WL_CONNECTED ){ 

        String myString = tempRoute + String(GetTemperature());
        
        char charArray[myString.length() + 1];
        myString.toCharArray(charArray, myString.length() + 1);
        
        httpGETRequest(charArray);
    }
    else {
      Serial.println("WiFi Disconnected");
    }


  delay(dataInterval * 1000);
}
String httpGETRequest(const char* route) {
  WiFiClient client;
  HTTPClient http;
    
  http.begin(client, route);
  
  int httpResponseCode = http.GET();

  String payload = "--"; 
  
  if (httpResponseCode>0) {
    Serial.print("HTTP Response code: ");
    Serial.println("Data Sent to Server Successfully");
    payload = http.getString();
  }
  else {
    Serial.print("Error code: ");
    Serial.println(httpResponseCode);
  }
  // Free resources
  http.end();

  return payload;

}