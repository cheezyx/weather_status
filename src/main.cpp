#include <Bridge.h>
#include <Arduino.h>
#include <Process.h>
#include <ArduinoJson.h>
#include <SSD1306Ascii.h>
#include <SSD1306AsciiWire.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET     -1
#define SCREEN_ADDRESS 0x3C

SSD1306AsciiWire display;
static const unsigned long FETCH_INTERVAL = 3600000; // 1 hour in milliseconds

static unsigned long lastFetch = 0;

void fetchWeather()
// Change lat and lon to your desired coordinates
{
  char url[180];
  snprintf(
    url,
    sizeof(url),
     "https://api.open-meteo.com/v1/forecast?latitude=0.0&longitude=0.0&current=temperature_2m&timezone=auto"
    );
  
    Process process;
    process.begin("curl");
    process.addParameter("-k");
    process.addParameter("-fsS");
    process.addParameter("--max-time");
    process.addParameter("20");
    process.addParameter(url);

    int result = process.run();
    if (result !=0) {
      display.clear();
      display.setFont(System5x7);
      display.setCursor(0, 0);
      display.println(F("Error fetching data."));
      display.setCursor(0, 1);
      display.print(F("curl exited with code: "));
      display.setCursor(0, 2);
      display.print(result);
      return;
    }

    StaticJsonDocument<64> filter;
    filter["current"]["time"] = true;
    filter["current"]["temperature_2m"] = true;

    StaticJsonDocument<96> doc;
    DeserializationError error = deserializeJson(doc, process, DeserializationOption::Filter(filter));

    if (error) {
      display.clear();
      display.setFont(System5x7);
      display.setCursor(0, 0);
      display.println(F("Error parsing JSON."));
      return;
    }

    if (doc["current"]["time"].isNull() || doc["current"]["temperature_2m"].isNull()) {
      display.clear();
      display.setFont(System5x7);
      display.setCursor(0, 0);
      display.println(F("Missing data in JSON."));
      return;
    }

    const char* timestamp = doc["current"]["time"];
    float temperature = doc["current"]["temperature_2m"].as<float>();

    char formattedTime[18];
    snprintf(formattedTime, sizeof(formattedTime), "%.10s %.5s", timestamp, timestamp + 11);

    display.clear();
    display.setFont(lcdnums14x24);
    display.setCursor(17, 1);
    display.print(temperature, 1);
    display.setFont(System5x7);
    display.setCursor(90, 4);
    display.print("C");
    display.setCursor(15, 5);
    display.print("Data fetched at:");
    display.setCursor(15, 6);
    display.print(formattedTime);
  }


void setup() {
  Serial.begin(9600);
  Wire.begin();
  display.begin(&Adafruit128x64, SCREEN_ADDRESS);
  display.setFont(System5x7);

  Bridge.begin();

  fetchWeather();
  lastFetch = millis();

}

void loop()
{
  if (millis() - lastFetch >= FETCH_INTERVAL) {
    lastFetch = millis();
    fetchWeather();
  }
}