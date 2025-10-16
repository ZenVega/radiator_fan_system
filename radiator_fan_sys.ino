#include "DHT.h"
#include "esp_sleep.h"

#define DHTTYPE DHT22
#define PIN_DHT22 32

#define SLEEP_MINS 10 //in minutes
#define CHECK_INTERVAL 10 //is seconds
#define TEMP_THRESH 25 //in deg_C
#define DEBUG true

const int fanSwitchPin = 14;
int counter;

DHT dht(PIN_DHT22, DHTTYPE);
float humidity, temperature;

void printReading(float humidity, float temperature)
{
    Serial.print("Humidity: ");
    Serial.print(humidity);
    Serial.print("%, Temperature: ");
    Serial.print(temperature);
    Serial.print("\n");
}

void setup()
{
  Serial.begin(9600);
  pinMode(fanSwitchPin, OUTPUT);
dht.begin();
}

void loop()
{
    counter = 0;
    humidity = dht.readHumidity();
    while (counter < 5)
    {
        temperature = dht.readTemperature();
        if (DEBUG)
            printReading(humidity, temperature);
        if (temperature > TEMP_THRESH )
            counter++;
        else
            break;
    }
    if (counter == 5)
    {
        digitalWrite(fanSwitchPin, HIGH);
        delay(CHECK_INTERVAL * 1000);
    }
    else
    {
        digitalWrite(fanSwitchPin, LOW);
        esp_sleep_enable_timer_wakeup(SLEEP_MINS * 60ULL * 1000000ULL);
        esp_deep_sleep_start();
    }
}
