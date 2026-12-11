# Smart Home Automation and Security System

## Project Overview

This project is an Arduino-based Smart Home Automation and Security System designed to combine home security, environmental monitoring, garden management, and remote control.

The system includes RFID-based access control, a servo-operated garage mechanism, fire and gas detection, temperature and humidity monitoring, and automatic garden irrigation. It also supports Bluetooth communication with a mobile phone, allowing the user to send commands and receive sensor readings.

## Main Features

### Security and Access Control
- RFID authentication using the MFRC522 module.
- Identification of authorized and unauthorized cards.
- Servo motor operation to simulate opening and closing a garage door.
- Green LED indicators for access status.

### Fire Detection
- Flame detection using a flame sensor.
- Buzzer activation when a flame is detected.

### Gas Monitoring
- Gas sensor readings collected through an analog input.
- Conversion of readings into percentage-based values.
- Gas level display on the LCD.

### Temperature and Humidity Monitoring
- Temperature and humidity measurement using a DHT11 sensor.
- Temperature display on the LCD.
- Automatic relay control based on a configured temperature threshold of 33°C.

### Smart Garden and Irrigation
- Soil moisture monitoring using an analog soil moisture sensor.
- Automatic relay control based on the calculated soil moisture percentage.
- Irrigation relay activation when the calculated moisture level falls below 50%.

### Bluetooth Communication
- Wireless communication with a mobile phone through a Bluetooth module.
- Remote commands for controlling selected system components.
- Intended remote access to sensor readings.

## Hardware Components

| Component | Purpose |
|---|---|
| Arduino Mega 2560 | Main controller |
| MFRC522 RFID module | RFID access control |
| RFID card or tag | User authentication |
| Servo motor | Garage mechanism |
| 16x2 I2C LCD | Displaying sensor readings |
| DHT11 sensor | Temperature and humidity monitoring |
| Flame sensor | Fire detection |
| Gas sensor | Gas monitoring |
| Soil moisture sensor | Soil moisture monitoring |
| Relay module | Switching connected devices |
| Bluetooth module | Wireless phone communication |
| Green LEDs | Access status indication |
| LED | Lighting control |
| Buzzer | Audible alert |

## Pin Configuration

| Component | Arduino Mega Pin |
|---|---|
| Relay 1 | D4 |
| Relay 2 | D5 |
| Flame sensor | D6 |
| LED | D7 |
| DHT11 data | D8 |
| Buzzer | D9 |
| Servo signal | D10 |
| RFID RST | D11 |
| RFID SS (SDA) | D53 |
| RFID MOSI | D51 |
| RFID MISO | D50 |
| RFID SCK | D52 |
| Gas sensor | A1 |
| Soil moisture sensor | A0 |
| Green LED 1 | D48 |
| Green LED 2 | D49 |
| LCD SDA | SDA |
| LCD SCL | SCL |

The RFID reader uses the Arduino Mega's SPI interface, and the LCD uses its I2C interface.

## Software and Libraries

The project uses the Arduino IDE and the following libraries:

- `SPI.h`
- `MFRC522.h`
- `LiquidCrystal_I2C.h`
- `Servo.h`
- `DHT.h`
- `SoftwareSerial.h`

## System Operation

The Arduino Mega acts as the central controller. It initializes the connected components and repeatedly checks the RFID reader and environmental sensors.

When an RFID card is scanned, its ID is compared with the configured master card ID. If the ID matches, access is granted, the servo moves to 90 degrees, and the green LEDs turn on temporarily. If the ID does not match, access is denied and the garage remains closed.

The system also reads the flame, gas, soil moisture, temperature, and humidity sensors. The buzzer responds to flame detection. Relay 1 is controlled according to the temperature reading, while Relay 2 is controlled according to the calculated soil moisture percentage. The LCD displays the temperature and gas percentage.

Bluetooth communication is intended to provide a mobile-phone interface for sending control commands and receiving readings.

## Serial Control Commands

The program contains the following command mappings:

| Command | Function |
|---|---|
| `1` | Turn the LED on |
| `2` | Turn the LED off |
| `3` | Open the garage and turn on the green LEDs |
| `4` | Close the garage and turn off the green LEDs |
| `5` | Set Relay 1 to its active state, then wait 5 seconds |
| `6` | Set Relay 1 to its active state, then wait 6 seconds |
| `7` | Set Relay 1 to its active state, then wait 7 seconds |
| `8` | Set Relay 1 to its active state, then wait 8 seconds |
| `9` | Set Relay 1 to its active state, then wait 9 seconds |
| `0` | Set Relay 1 to its inactive state |

The command handling in the supplied sketch reads from the hardware `Serial` interface. The Bluetooth module's `SoftwareSerial` object is declared, but it is not used in the supplied code. Bluetooth command reception and transmission of sensor readings therefore depend on the communication code and wiring used in the complete project.

## Installation and Setup

1. Install the Arduino IDE.
2. Install the libraries listed in the Software and Libraries section.
3. Connect the components according to the pin configuration table.
4. Open the `.ino` sketch in the Arduino IDE.
5. Select **Arduino Mega 2560** as the board.
6. Select the correct serial port.
7. Upload the sketch to the Arduino.
8. Connect the Bluetooth module and a compatible mobile application, using the communication settings required by the module.
9. Test the RFID reader, sensors, relays, servo, LCD, and phone communication.

## Configuration

The authorized RFID card ID is stored in the `MasterTag` variable. To authorize another card, replace its value with the UID of the intended RFID card.

The current program uses these thresholds:

- Temperature threshold: 33°C.
- Soil moisture threshold: 50% of the mapped sensor reading.

The gas and soil moisture percentages are calculated by mapping raw analog readings. They are not calibrated measurements of actual gas concentration or volumetric soil moisture.

## Project Objectives

- Integrate multiple sensors and actuators using an Arduino microcontroller.
- Implement RFID-based access control.
- Build a servo-operated garage mechanism.
- Monitor environmental conditions and detect potential hazards.
- Automate garden irrigation based on soil moisture readings.
- Provide remote interaction through a mobile phone.
- Demonstrate practical applications of embedded systems and home automation.

## Safety Notice

This project is an educational prototype. It should not replace certified fire alarms, gas detectors, irrigation controllers, or home security equipment. Test relay connections and all externally powered devices carefully.

## Technologies

Arduino, C/C++, Arduino Mega, RFID, Bluetooth communication, sensor integration, embedded systems, and home automation.
