# AI-Based Temperature Anomaly Detection Using NodeMCU ESP8266 and KiwisIoT

## Project Overview

This project monitors environmental temperature and humidity using a NodeMCU ESP8266 and DHT11 sensor.

The system identifies abnormal temperature conditions by checking configured temperature limits and sudden changes in readings. When an anomaly is detected, a buzzer and red LED activate. Sensor readings and anomaly status are transmitted to the KiwisIoT platform through Wi-Fi.

## Features

- Real-time temperature monitoring.
- Humidity monitoring.
- Upper and lower temperature limit checking.
- Sudden temperature change detection.
- Buzzer-based alert system.
- Red LED anomaly indication.
- Green LED normal indication.
- Wireless monitoring through KiwisIoT.

## Hardware Requirements

| No. | Component | Quantity |
|---|---|---:|
| 1 | NodeMCU ESP8266 | 1 |
| 2 | DHT11 Temperature and Humidity Sensor | 1 |
| 3 | Active Buzzer Module | 1 |
| 4 | Red LED Module | 1 |
| 5 | Green LED Module | 1 |
| 6 | Breadboard | 1 |
| 7 | Jumper Wires | 1 set |
| 8 | USB Cable | 1 |

## Software Requirements

- Arduino IDE
- ESP8266 Board Package
- KiwisIoT Library
- DHT Sensor Library
- Adafruit Unified Sensor Library
- Wi-Fi Connection

## Circuit Connections

### DHT11 Sensor

| DHT11 Pin | NodeMCU Pin |
|---|---|
| VCC | 3V3 |
| DATA | D4 |
| GND | GND |

### Active Buzzer

| Buzzer Pin | NodeMCU Pin |
|---|---|
| IN / SIG | D7 |
| VCC | 3V3 (if supported) |
| GND | GND |

### Red LED Module

| LED Pin | NodeMCU Pin |
|---|---|
| Signal | D5 |
| VCC | 3V3 |
| GND | GND |

### Green LED Module

| LED Pin | NodeMCU Pin |
|---|---|
| Signal | D6 |
| VCC | 3V3 |
| GND | GND |

**Note:** Use LED modules with built-in current-limiting resistors. Check the buzzer voltage and current requirements before connecting.

## Working Principle

1. DHT11 measures the surrounding temperature and humidity.
2. NodeMCU reads the sensor values.
3. The program checks the temperature against the configured upper and lower limits.
4. It compares consecutive readings to identify sudden changes.
5. If an anomaly is detected, the buzzer and red LED activate.
6. If the temperature is within the configured range, the green LED activates.
7. Sensor readings and anomaly status are sent to KiwisIoT.

## KiwisIoT Dashboard Channels

| Channel | Parameter | Description |
|---|---|---|
| 0 | Temperature | Temperature in °C |
| 1 | Humidity | Relative humidity in % |
| 2 | Anomaly Status | 0 = Normal, 1 = Anomaly |

## Arduino Code

```cpp
#include <ESP8266WiFi.h>
#include <DHT.h>
#include <KiwisIoT.h>

const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";
const char* topic = "YOUR_KIWISIOT_TOPIC";

KiwisIoT kiwisiot(ssid, password, topic);

#define DHT_PIN D4
#define DHT_TYPE DHT11

#define BUZZER_PIN D7
#define RED_LED D5
#define GREEN_LED D6

DHT dht(DHT_PIN, DHT_TYPE);

const float MAX_TEMP = 35.0;
const float MIN_TEMP = 10.0;
const float SUDDEN_CHANGE_LIMIT = 5.0;

unsigned long previousMillis = 0;
const unsigned long interval = 2500;

float temperature = 0;
float humidity = 0;
float previousTemperature = 0;

bool firstReading = true;
int anomalyStatus = 0;

void setup() {
  Serial.begin(115200);

  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);

  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(RED_LED, LOW);
  digitalWrite(GREEN_LED, HIGH);

  dht.begin();

  Serial.println("Temperature Anomaly Detection");
  Serial.println("System Starting...");

  kiwisiot.begin();

  Serial.println("System Ready");
}

void loop() {
  kiwisiot.run();

  if (millis() - previousMillis >= interval) {
    previousMillis = millis();

    float newTemperature = dht.readTemperature();
    float newHumidity = dht.readHumidity();

    if (isnan(newTemperature) || isnan(newHumidity)) {
      Serial.println("DHT11 Reading Failed");
      return;
    }

    temperature = newTemperature;
    humidity = newHumidity;

    bool temperatureLimitExceeded =
      (temperature > MAX_TEMP || temperature < MIN_TEMP);

    bool suddenChange = false;

    if (!firstReading) {
      suddenChange =
        (abs(temperature - previousTemperature)
        >= SUDDEN_CHANGE_LIMIT);
    }

    anomalyStatus =
      (temperatureLimitExceeded || suddenChange) ? 1 : 0;

    if (anomalyStatus == 1) {
      digitalWrite(RED_LED, HIGH);
      digitalWrite(GREEN_LED, LOW);
      digitalWrite(BUZZER_PIN, HIGH);
    } else {
      digitalWrite(RED_LED, LOW);
      digitalWrite(GREEN_LED, HIGH);
      digitalWrite(BUZZER_PIN, LOW);
    }

    Serial.println("-------------------------");

    Serial.print("Temperature: ");
    Serial.print(temperature);
    Serial.println(" C");

    Serial.print("Humidity: ");
    Serial.print(humidity);
    Serial.println(" %");

    Serial.print("Anomaly Status: ");
    Serial.println(anomalyStatus ? "ANOMALY DETECTED" : "NORMAL");

    kiwisiot.send("0", temperature);
    kiwisiot.send("1", humidity);
    kiwisiot.send("2", anomalyStatus);

    previousTemperature = temperature;
    firstReading = false;
  }
}
```

## Installation and Setup

1. Install Arduino IDE.
2. Install the ESP8266 board package.
3. Install the KiwisIoT library.
4. Install the DHT Sensor Library.
5. Install the Adafruit Unified Sensor Library.
6. Connect all hardware components.
7. Enter your Wi-Fi credentials.
8. Enter your KiwisIoT topic.
9. Select NodeMCU 1.0 (ESP-12E Module).
10. Select the correct COM port.
11. Upload the code.
12. Open Serial Monitor at 115200 baud.
13. Monitor temperature, humidity, and anomaly status on KiwisIoT.

## Expected Output

### Normal Condition

- Green LED: ON
- Red LED: OFF
- Buzzer: OFF
- Dashboard Status: NORMAL

### Anomaly Detected

- Green LED: OFF
- Red LED: ON
- Buzzer: ON
- Dashboard Status: ANOMALY DETECTED

## Applications

- Smart home monitoring.
- Server room temperature monitoring.
- Laboratory monitoring.
- Industrial temperature monitoring.
- Storage room monitoring.
- Environmental safety systems.

## Future Improvements

- Collect historical temperature readings.
- Implement machine-learning-based anomaly detection.
- Add mobile notifications.
- Store temperature history.
- Add automated reports and alerts.
- Monitor multiple locations using additional sensors.

## Project Links:https://www.hackster.io/prakatheesh2105/iot-based-temperature-anomaly-detection-use-esp8266-kiwiot-fff768

- **KiwisIoT Platform:** https://kiwisiot.in/
- **GitHub – KiwisIoT Projects:** https://github.com/Kiwistron/KiwisIoT-Projects
