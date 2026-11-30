# Visionary Smart Specs
### AI-Powered Assistive Smart Glasses for Visually Impaired People

<p align="center">
  <strong>Embedded Systems | ESP32-CAM | Computer Vision | Artificial Intelligence | IoT</strong>
</p>

## 1. Project Overview

Visionary Smart Specs is an AI-powered assistive wearable system designed to help visually impaired individuals understand their surrounding environment.

The system uses an ESP32-CAM as its main controller and image acquisition unit. A camera captures images of the user's surroundings, which are processed using the OpenAI GPT-4.1 Vision model through a secure HTTPS API request.

The generated image description is transmitted to a connected mobile application using WebSocket communication. The mobile application receives the text and converts it into audible speech using Text-to-Speech (TTS), allowing the user to hear information about the surrounding environment.

In addition to AI-based image understanding, the system integrates an MPU6050 accelerometer and a VL53L0X Time-of-Flight distance sensor for motion monitoring and distance measurement.

An OLED display provides system status and visual output, while a Telegram bot enables remote image capture and notifications for registered users.

## 2. Abstract

Visually impaired individuals often face difficulties identifying objects, understanding their surroundings and responding to unexpected situations. Visionary Smart Specs aims to address these challenges through the integration of embedded systems, artificial intelligence and wireless communication technologies.

The system is developed around an ESP32-CAM microcontroller module, which captures environmental images using its camera interface. The captured JPEG image is converted into Base64 format and transmitted to the OpenAI GPT-4.1 Vision model through an HTTPS-based API request.

The AI-generated description is received by the ESP32-CAM and transmitted to a connected mobile application through a WebSocket server. The mobile application converts the received text into speech, providing an audio-based interface for the user.

The system also integrates an MPU6050 accelerometer for acceleration monitoring and a VL53L0X Time-of-Flight sensor for distance measurement. An SSD1306 OLED display provides system status information. A Telegram bot supports user registration, remote image capture and notification delivery.

The overall design combines embedded hardware, sensor interfacing, cloud-based AI processing and IoT communication to develop a wearable assistive technology solution.

## 3. Project Objectives

- Develop an ESP32-CAM-based wearable assistive system.
- Capture images of the surrounding environment.
- Integrate AI-based image understanding using the OpenAI Vision API.
- Convert AI-generated descriptions into audible speech through a connected mobile application.
- Implement wireless communication between the embedded system and mobile application.
- Integrate an MPU6050 accelerometer for motion and acceleration monitoring.
- Integrate a VL53L0X sensor for distance measurement.
- Provide system status through an OLED display.
- Implement Telegram-based remote image capture and notifications.
- Develop a compact and integrated PCB for the wearable system.

## 4. System Architecture

### 4.1 Overall Block Diagram

```text
                 VISIONARY SMART SPECS
                         |
                    ESP32-CAM
                         |
              +----------+----------+
              |          |          |
           Camera      I2C        Wi-Fi
              |          |          |
        Image Capture    |     Internet
                         |          |
               +---------+----+     |
               |         |    |     |
            MPU6050   VL53L0X OLED  |
               |         |    |     |
               +---------+----+     |
                                    |
                              OpenAI API
                              GPT-4.1
                                    |
                              AI Description
                                    |
                              WebSocket
                                    |
                           Mobile Application
                                    |
                              Text-to-Speech
                                    |
                            Mobile Phone Speaker

                  Additional Communication
                           |
                      Telegram Bot
                           |
                    Registered Users
```

### 4.2 Functional Architecture

The system is divided into the following functional units:

1. Image Acquisition Unit
2. Embedded Processing Unit
3. Sensor Interfacing Unit
4. AI Image Analysis Unit
5. Wireless Communication Unit
6. Mobile Application and Audio Output Unit
7. OLED Display Unit
8. Telegram Notification Unit
9. Power Management Unit

## 5. Hardware Components

| Component | Quantity | Function |
|---|---:|---|
| ESP32-CAM | 1 | Main controller and image processing interface |
| Camera module | 1 | Environmental image capture |
| MPU6050 | 1 | Acceleration and gyroscope sensing |
| VL53L0X | 1 | Time-of-Flight distance measurement |
| SSD1306 OLED | 1 | System status and text display |
| TP4056 Boost module | 1 | Battery charging and power conversion |
| Push-button switches | As designed | Capture and user control |
| 10 kΩ resistors | 2 | I2C pull-up resistors |
| Battery | 1 | Portable power source |
| Programming header | 1 | Firmware programming interface |

### 5.1 ESP32-CAM

The ESP32-CAM acts as the central embedded controller.

Responsibilities:
- Capturing images through the camera interface.
- Managing the connected sensors and OLED display.
- Establishing Wi-Fi connectivity.
- Encoding captured images into Base64.
- Communicating with the OpenAI API.
- Managing WebSocket communication.
- Handling Telegram bot commands.
- Processing accelerometer measurements.

### 5.2 MPU6050

The MPU6050 is a 6-axis motion-tracking sensor containing:

- Three-axis accelerometer.
- Three-axis gyroscope.

In the current firmware, the accelerometer output registers are read through I2C.

The acceleration values are stored in:

```cpp
int16_t AcX, AcY, AcZ;
```

The firmware uses acceleration threshold conditions to identify possible accident events.

Note: The current implementation reads acceleration data, not gyroscope measurements.

### 5.3 VL53L0X

The VL53L0X is a Time-of-Flight (ToF) distance sensor.

Working principle:

1. The sensor emits infrared laser light.
2. The light reflects from an object.
3. The sensor detects the reflected light.
4. The internal ranging system calculates the distance.

The ESP32-CAM reads distance measurements using the Adafruit VL53L0X library.

### 5.4 OLED Display

The system uses an SSD1306-based OLED display.

Configuration:

| Parameter | Value |
|---|---|
| Display controller | SSD1306 |
| Resolution | 128 × 32 pixels |
| Communication | I2C |
| I2C address | 0x3C |
| SDA | GPIO14 |
| SCL | GPIO15 |
| Reset | Not separately connected in firmware |

The OLED displays initialization messages, Wi-Fi status, AI responses and system alerts.

### 5.5 Power Management

The PCB includes a TP4056-based battery charging and boost power section.

The power architecture includes:
- Battery charging input.
- Battery connection terminals.
- Boost converter output.
- 5 V and 3.3 V supply distribution.

The exact battery chemistry, capacity and regulator output ratings must be confirmed from the selected modules and assembled circuit.

## 6. ESP32-CAM Pin Configuration

The following pin mapping is extracted from the firmware.

### 6.1 I2C Peripheral Connections

| ESP32 GPIO | Connected Peripheral | Function |
|---|---|---|
| GPIO14 | OLED SDA | I2C Data |
| GPIO15 | OLED SCL | I2C Clock |
| GPIO14 | MPU6050 SDA | I2C Data |
| GPIO15 | MPU6050 SCL | I2C Clock |
| GPIO14 | VL53L0X SDA | I2C Data |
| GPIO15 | VL53L0X SCL | I2C Clock |

All three peripherals share the same I2C bus.

Firmware initialization:

```cpp
#define SDA_PIN 14
#define SCL_PIN 15

Wire.begin(SDA_PIN, SCL_PIN);
```

I2C device addresses:

| Device | Address |
|---|---|
| MPU6050 | 0x68 |
| OLED | 0x3C |
| VL53L0X | Default address 0x29 |

The VL53L0X address is its standard default address; the firmware does not explicitly configure an alternative address.

### 6.2 User Interface Connections

| ESP32 GPIO | Component | Function |
|---|---|---|
| GPIO2 | Capture button | Image capture input |
| GPIO4 | Camera flash LED | Flash LED pin definition |

Capture button configuration:

```cpp
#define BUTTON_PIN 2

pinMode(BUTTON_PIN, INPUT_PULLUP);
```

The button is activated when its input becomes LOW.

### 6.3 Camera Interface Connections

| Camera Signal | ESP32 GPIO |
|---|---:|
| PWDN | GPIO32 |
| RESET | Not connected |
| XCLK | GPIO0 |
| SIOD | GPIO26 |
| SIOC | GPIO27 |
| Y2 | GPIO5 |
| Y3 | GPIO18 |
| Y4 | GPIO19 |
| Y5 | GPIO21 |
| Y6 | GPIO36 |
| Y7 | GPIO39 |
| Y8 | GPIO34 |
| Y9 | GPIO35 |
| VSYNC | GPIO25 |
| HREF | GPIO23 |
| PCLK | GPIO22 |
| Flash LED | GPIO4 |

Camera clock configuration:

```cpp
config.xclk_freq_hz = 20000000;
```

The camera uses a 20 MHz external clock configuration.

### 6.4 I2C Pull-up Resistors

The PCB schematic shows two 10 kΩ pull-up resistors.

- SDA is pulled up to 3.3 V.
- SCL is pulled up to 3.3 V.

I2C uses open-drain communication lines. Pull-up resistors allow the bus lines to return to their HIGH state.

## 7. Communication Protocols

### 7.1 I2C

I2C is used for communication between the ESP32-CAM and the connected peripherals.

Signals:
- SDA: Serial Data.
- SCL: Serial Clock.

Connected devices:
- MPU6050.
- VL53L0X.
- SSD1306 OLED.

### 7.2 Camera DVP Interface

The camera communicates image data through a parallel digital video interface.

Important signals:
- D0–D7: Image data lines.
- PCLK: Pixel clock.
- VSYNC: Frame synchronization.
- HREF: Horizontal reference.
- XCLK: External camera clock.

### 7.3 Wi-Fi

The ESP32 connects to a wireless network using the ESP32 Wi-Fi interface.

```cpp
WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
```

Wi-Fi provides internet connectivity for:
- OpenAI API communication.
- Telegram bot communication.
- Network time synchronization.
- Mobile application communication through the WebSocket server.

### 7.4 HTTPS

HTTPS is used for secure communication with external cloud services.

The firmware communicates with:

- OpenAI API.
- Telegram Bot API.

The OpenAI request uses:

```text
https://api.openai.com/v1/chat/completions
```

### 7.5 WebSocket

The ESP32 hosts a WebSocket server on port 80.

```cpp
WebSocketsServer webSocket = WebSocketsServer(80);
```

WebSocket enables bidirectional communication between the ESP32 and the connected mobile application.

The AI response is transmitted using:

```cpp
webSocket.broadcastTXT(
    responseContent.c_str(),
    responseContent.length()
);
```

### 7.6 NTP

Network Time Protocol is used to synchronize the system clock.

Servers configured:

- time.google.com
- time.cloudflare.com
- pool.ntp.org

The firmware configures Indian Standard Time (UTC+05:30).

## 8. Software Tools and Libraries

| Library | Purpose |
|---|---|
| WiFi.h | Wireless network connectivity |
| WiFiClientSecure.h | Secure network communication |
| UniversalTelegramBot.h | Telegram bot integration |
| EEPROM.h | Persistent storage of registered users |
| HTTPClient.h | HTTP/HTTPS API requests |
| Base64.h | Image Base64 encoding |
| esp_camera.h | Camera configuration and image capture |
| Adafruit_GFX.h | Graphics and text rendering |
| Wire.h | I2C communication |
| Adafruit_SSD1306.h | OLED display control |
| ArduinoJson.h | JSON serialization and parsing |
| Adafruit_VL53L0X.h | Distance sensor interface |
| WebSocketsServer.h | WebSocket server implementation |

### Development Platform

- Microcontroller: ESP32-CAM
- Programming environment: Arduino framework
- Programming language: Embedded C++ 
- AI service: OpenAI GPT-4.1 Vision
- Wireless connectivity: Wi-Fi
- Messaging service: Telegram Bot API

## 9. Firmware Architecture

The firmware is organized into functional modules.

| Module | Main Functions |
|---|---|
| Display Management | `displayCenteredText()` |
| Wi-Fi Management | `setupWiFi()` |
| Time Synchronization | `setupTime()` |
| Telegram Management | `bot_setup()`, `check_telegram_messages()` |
| User Registration | `addChatID()`, `removeChatID()` |
| EEPROM Storage | `saveChatIDs()`, `loadChatIDs()` |
| Notifications | `broadcastMessage()` |
| Camera Control | `captureAndAnalyzeImage()` |
| Image Encoding | `encodeImageToBase64()` |
| AI Processing | `AnalyzeImage()` |
| HTTP Communication | `sendPostRequest()` |
| WebSocket Management | `onWebSocketEvent()` |
| Motion Monitoring | `getacceldata()` |
| Main Program | `setup()`, `loop()` |

## 10. Working Principle

### Step 1: System Initialization

When the device is powered ON:

1. Serial communication is initialized at 115200 baud.
2. Capture button is configured as an input with internal pull-up.
3. I2C communication is initialized.
4. OLED display is initialized.
5. VL53L0X sensor is initialized.
6. MPU6050 is awakened by writing to its power management register.
7. Wi-Fi connectivity is established.
8. Network time is synchronized.
9. Telegram bot configuration is initialized.
10. Camera configuration is loaded and the camera is initialized.
11. Continuous distance measurement is started.
12. WebSocket server is started.

### Step 2: Image Capture

When the user presses the capture button:

1. ESP32 detects the LOW state at GPIO2.
2. The camera captures an image.
3. The image is stored in the camera frame buffer.
4. The JPEG image is converted into Base64 format.
5. The image buffer is released after encoding.

### Step 3: AI Image Analysis

The encoded image is sent to the OpenAI API.

The firmware creates a JSON payload containing:

- Model name: GPT-4.1.
- User message.
- Image URL containing Base64 data.
- Image detail setting.
- Maximum response token configuration.

The request is transmitted using HTTPS POST.

### Step 4: AI Response Processing

The ESP32 receives the API response.

ArduinoJson is used to extract:

```cpp
responseDoc["choices"][0]["message"]["content"]
```

The extracted description is stored in:

```cpp
String responseContent;
```

### Step 5: Output to Mobile Application

The AI-generated text is transmitted through WebSocket.

The connected mobile application receives the text and performs Text-to-Speech conversion.

The mobile phone speaker produces the audible description.

### Step 6: Sensor Monitoring

The VL53L0X sensor continuously measures distance using the ranging interface.

The MPU6050 accelerometer values are read periodically.

The firmware evaluates the acceleration values against predefined threshold conditions.

### Step 7: Accident Alert

When the programmed acceleration conditions are satisfied:

1. An accident alert message is generated.
2. The OLED displays the alert.
3. The message is broadcast to registered Telegram users.
4. A camera image is captured and sent through Telegram.

### Step 8: Telegram Remote Control

Registered Telegram users can send commands:

| Command | Function |
|---|---|
| `/start` | Register for notifications |
| `/stop` | Unregister |
| `/help` | Display available commands |
| `/status` | Check system status |
| `/capture` | Request camera capture |
| `/list` | Display registered users |

## 11. Data Storage and User Management

The firmware uses EEPROM emulation to retain Telegram user information.

Configuration:

```cpp
const int MAX_CHAT_IDS = 10;
const int EEPROM_SIZE = 1024;
```

The `ChatIDStorage` structure stores:

- Registered user count.
- Telegram chat IDs.
- User names.

The `saveChatIDs()` function stores the registered information.

The `loadChatIDs()` function retrieves previously stored information during initialization.

The `addChatID()` function registers a new user.

The `removeChatID()` function removes a registered user.

## 12. AI Integration

The project uses the OpenAI GPT-4.1 model for image analysis.

API endpoint:

```text
https://api.openai.com/v1/chat/completions
```

Image processing pipeline:

```text
Camera Image
     |
     v
JPEG Frame Buffer
     |
     v
Base64 Encoding
     |
     v
JSON Payload
     |
     v
HTTPS POST Request
     |
     v
OpenAI GPT-4.1
     |
     v
AI Generated Description
     |
     v
OLED + WebSocket
```

The AI model generates a textual description based on the submitted image.

The ESP32-CAM handles image acquisition and API communication; image understanding is performed by the cloud-based AI model.

## 13. Mobile Application Integration

The mobile application provides the audio interface for the system.

Communication process:

1. The ESP32-CAM starts a WebSocket server.
2. The mobile application connects to the ESP32 WebSocket server.
3. The ESP32 sends AI-generated text to connected clients.
4. The application receives the text.
5. Text-to-Speech functionality converts the description into speech.
6. The audio is played through the mobile phone speaker.

The mobile application is therefore an important part of the overall audio output architecture.

## 14. Power Supply Architecture

The PCB integrates a TP4056-based battery charging and boost arrangement.

The system distributes power through 5 V and 3.3 V supply rails.

The following connections and ratings will be documented after verification of the actual battery and assembled power circuit:

- Battery voltage and capacity.
- Charging input voltage.
- Boost converter output voltage.
- ESP32-CAM supply requirements.
- Peripheral supply requirements.
- Power consumption.

## 15. Current Implementation Notes

The following distinctions are important when evaluating the actual firmware:

| Feature | Implementation status |
|---|---|
| Camera image capture | Implemented |
| Base64 image encoding | Implemented |
| OpenAI image analysis | Implemented |
| OLED text output | Implemented |
| WebSocket text transmission | Implemented |
| Mobile TTS | Performed by external mobile application |
| MPU6050 acceleration reading | Implemented |
| Acceleration threshold alert | Implemented |
| VL53L0X distance reading | Implemented |
| Obstacle warning logic | Not present in supplied firmware |
| Telegram user registration | Implemented |
| Telegram image sending | Implemented |
| Flash switch control | Requires firmware verification |
| ON/OFF power switch | Hardware-level control |

## 16. Future Enhancements

- Implement distance-based obstacle warning notifications.
- Improve accident detection using calibrated accelerometer and gyroscope data.
- Optimize image transmission and processing latency.
- Implement secure WebSocket communication.
- Improve mobile application connectivity and reconnection handling.
- Add low-battery monitoring.
- Improve power consumption for extended wearable operation.
- Enhance AI descriptions for assistive navigation.

## 17. Project Outcome

Visionary Smart Specs demonstrates the integration of embedded hardware, sensor interfacing, camera-based image acquisition, cloud AI services and IoT communication.

The project combines ESP32-CAM firmware, I2C peripheral communication, HTTPS-based AI integration, WebSocket data transmission and Telegram notifications to provide an assistive wearable technology platform.

---

**Project:** Visionary Smart Specs  
**Controller:** ESP32-CAM  
**Programming:** Embedded C++ / Arduino Framework  
**AI Model:** OpenAI GPT-4.1  
**Communication:** I2C, Wi-Fi, HTTPS, WebSocket  
**Sensors:** MPU6050, VL53L0X  
**Display:** SSD1306 OLED  
**Notification:** Telegram Bot API

