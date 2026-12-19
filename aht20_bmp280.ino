#include <Wire.h>
#include <Adafruit_AHTX0.h>
#include <Adafruit_BMP280.h>

Adafruit_BMP280 bmp280;
Adafruit_AHTX0 aht20;

void setup() {
 Serial.begin(9600);
 delay(1000);
 Serial.println("Arduino has started!");
 Wire.begin();
 if ( aht20.begin() == false ){ 
  Serial.println("AHT20 not detected. Freezing.");
   while (true){
   }
 }
Serial.println("AHT20 found");

 if( bmp280.begin() == false){
    Serial.println("BMP280 not detected. Freezing.");
    while (true){ 
    }
  }
  Serial.println("BMP280 found.");
}


void loop() {
 sensors_event_t humidity, sensor1;
 aht20.getEvent (&humidity, 
                 &sensor1);
 //Serial.print("Temperature: ");
 //Serial.print(sensor1.temperature);
 //Serial.println(" C");
 float temperature2 = bmp280.readTemperature();
 //Serial.print("Temperature: "); 
 //Serial.print(temperature2);
 //Serial.println(" C");
 Serial.print("Temeprature: ");
 Serial.print((sensor1.temperature + temperature2) /2 );
 Serial.println(" °C");

float pressure = bmp280.readPressure() / 100;
 Serial.print("Pressure:    ");
 Serial.print(pressure);
 Serial.println(" hPa");

 Serial.print("Humidity:    ");
 Serial.print(humidity.relative_humidity);
 Serial.println(" % rH");
 
 float altitude = bmp280.readAltitude(1006.7); //nyomást időjáráshoz megfelelően beállítani!
 Serial.print("Approx altitude: ");
 Serial.print(altitude);
 Serial.println(" m");

 delay (1000);
}