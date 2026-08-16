 SafeSip — IoT-Based Breast Milk Viability Monitoring System

Project Overview

**SafeSip** is an IoT-based prototype developed to explore real-time monitoring of stored breast milk conditions using sensor-based technology.

The system integrates an **ESP32 microcontroller, thermistor, and MQ gas sensor** to continuously monitor temperature and spoilage-related gas variations. Based on predefined prototype threshold values, the system classifies the monitored condition into **Safe, Warning, or Not Safe** and provides both local and remote alerts.

The prototype demonstrates the application of **IoT, embedded systems, sensor integration, and wireless communication** in a biomedical engineering context.

 Objectives

* To develop a real-time sensor-based monitoring prototype for stored breast milk conditions.
* To continuously monitor temperature and spoilage-related gas variations.
* To implement threshold-based condition classification.
* To provide immediate local alerts through a buzzer.
* To enable remote monitoring through Telegram notifications.
* To improve monitoring reliability using software-based filtering and fail-safe mechanisms.

System Architecture

The system consists of three major layers:

**Sensing Layer**
Thermistor and MQ gas sensor acquire temperature and gas-related measurements.

**Processing Layer**
The ESP32 receives, processes, and evaluates the sensor readings against predefined threshold values.

**Alert & Communication Layer**
The system provides local alerts through a buzzer and communicates status notifications remotely through Telegram.

Hardware Components

* ESP32 Microcontroller
* Thermistor
* MQ Gas Sensor
* Buzzer
* LED Indicators
* Resistors
* Breadboard
* Connecting Wires

 Software and Technologies

* Arduino IDE
* Embedded C/C++
* ESP32
* IoT Communication
* Telegram Bot
* Sensor Data Processing

 Working Methodology

1. The thermistor continuously measures the temperature of the stored milk environment.
2. The MQ gas sensor monitors changes in gas concentration associated with potential spoilage conditions.
3. Sensor readings are acquired by the ESP32.
4. The collected data is processed and compared with predefined prototype thresholds.
5. The system determines the corresponding status: **Safe, Warning, or Not Safe**.
6. When an abnormal condition is detected, the local buzzer is activated.
7. The corresponding status is also communicated through Telegram for remote notification.
8. Debouncing logic and threshold smoothing are incorporated to reduce unstable sensor responses.
9. Fail-safe mechanisms are implemented to improve the reliability of the alert system.

 Development Process

The initial prototype was explored using the **Arduino platform**. During development, limitations related to memory and wireless communication presented challenges for implementing reliable real-time IoT functionality.

The system was subsequently migrated to the **ESP32 platform**, providing integrated Wi-Fi connectivity and improved capabilities for wireless communication.

Key Features

* Real-time sensor monitoring
* Temperature monitoring
* Gas concentration monitoring
* Threshold-based condition classification
* Local audible alert
* Wireless Telegram notification
* ESP32-based IoT communication
* Sensor data processing
* Debouncing and threshold smoothing
* Fail-safe alert mechanism

Project Outcome

The project provided practical experience in **embedded systems, sensor integration, IoT communication, and biomedical technology development**. It also provided an opportunity to understand the challenges involved in designing a real-time monitoring prototype and improving its reliability through iterative development.

 Future Scope

* Integration of additional sensing parameters
* Improved sensor calibration and validation
* Cloud-based data storage and visualization
* Development of a dedicated mobile application
* Multi-bottle monitoring for hospital environments
* Advanced data analytics for trend monitoring
* Machine learning-based condition prediction
* Development of a dedicated smart bottle/container prototype

 Disclaimer

SafeSip is an **academic prototype developed for educational and research purposes**. The sensor thresholds and classification approach used in this prototype are experimental and should not be considered a substitute for established clinical, microbiological, or food-safety assessment procedures.


