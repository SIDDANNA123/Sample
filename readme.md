SIWG917Y111MGABA (Dev Kit)  MQTT Client – Wi-Fi Calibration Request/Response

 Overview: 
This project demonstrates an authenticated MQTT client implementation on the
Silicon Labs Si91x Wi-Fi module using Simplicity Studio.

The application connects to a Wi-Fi network, establishes an MQTT connection with
username/password authentication, publishes a calibration request, and listens
for a calibration response from the server.


Features
- Wi-Fi client connection (2.4 GHz)
- MQTT authentication (username & password)
- Unique Client ID (MAC-based)
- Subscribe → Publish → Receive flow
- Request–Response pattern over MQTT
- Clean session disabled for stability
- Event-driven MQTT callbacks


Hardware Requirements
- Silicon Labs Si91x Wi-Fi module
- USB-to-UART / Debug interface
- 2.4 GHz Wi-Fi Access Point
- MQTT Broker (local or cloud)


Software Requirements
- Simplicity Studio 6
- WiseConnect SDK for Si91x
- GCC ARM toolchain (installed via Simplicity Studio)
- MQTT broker (tested on port 1883)

 Configuration Details

Wi-Fi
- SSID configured via Simplicity Studio Wi-Fi profile
- DHCP enabled

MQTT
Parameter     : Value 

Broker IP     :  145.223.23.182  (We can use either one like Broker IP or Broker Host Name)
Broker Host Name : srv639883.hstgr.cloud
Port          : 1883
Username      : device1 
Password      : device1@4321
Clean Session : Disabled 
Keep Alive  60 seconds 

Topics
Publish Topic:
devices/<MAC>/calibration/request

Subscribe Topic:
devices/<MAC>/calibration/response

.......................................................................................
RoboExo Project (Version: 0.0.1)
........................................................................................
Hardware: SiW917Y-EK2708A Dev. kit With (SOM : SIWG917Y111MGABA)
Date: 23-12-2025
Developer: Siddanna
Status:     

Wi-Fi
- Wi-Fi client interface initializes successfully
- Device connects to the configured 2.4 GHz Wi-Fi network
- SSID connection is stable
- Device MAC address is read correctly

MQTT Connection
- MQTT client initializes successfully
- Authenticated MQTT connection using username and password
- Unique MQTT Client ID (MAC-based) to avoid broker conflicts
- Clean session disabled for stable broker behavior
- Keep-alive mechanism working (60 seconds)

MQTT Messaging Flow
- Successful subscription to calibration response topic


Date: 26-12-2025
Developer: Siddanna
- Removed all hard-coded MAC address macros

- Retrieved Wi-Fi MAC address at runtime using
sl_wifi_get_mac_address()

- Converted MAC ID to string format (AA:BB:CC:DD:EE:FF)

- Generated dynamic MQTT Client ID using MAC
SIWG917 <MAC>


Date: 31-12-2025
Developer: Siddanna

- UART driver integrated successfully with MQTT application

- UART initialization confirmed via terminal logs

- UART RTOS task running independently without affecting MQTT

- Verified stable coexistence of UART, Wi-Fi, and MQTT

- System operates in an event-driven, non-blocking manner

Date: 06-01-2026
Developer: Siddanna

- I²C driver integrated successfully with the main MQTT application

- ULP I²C pin configuration completed using Pin Tool

- I²C software component added and driver instance generated

- I²C communication verified on oscilloscope (START, data, ACK, STOP)

- I²C device access implemented in a non-blocking, event-driven manner alongside Wi-Fi and MQTT

Date: 12-01-2026  
Developer: Siddanna  

SD Card (SPI + FatFS) Integration – Status Update

SPI-based microSD card interface integrated successfully with the main MQTT application  
Used generic microSD adapter module (SPI mode) instead of MikroE Click board  
SPI configured as Master on SIWG917 without impacting Wi-Fi or MQTT functionality  

FatFS file system integrated and initialized correctly  
SD card detected and mounted successfully  
FAT32 file system verified through volume information logs  

Directory and file operations implemented:
- Created directory `/logs` on SD card
- Created and opened file `logs/hello.txt`
- Appended data safely using file seek
- Verified write and read operations through UART logs  

Time handling configuration aligned with FatFS requirements  
Resolved build and linker issues related to Sleeptimer and FAT timestamp support  
System now builds and runs cleanly without warnings or errors  

Coexistence verified:
- SPI (SD card)
- UART
- I²C
- Wi-Fi
- MQTT  

All peripherals operate in an event-driven, non-blocking manner  
System stability confirmed during SD card read/write while MQTT is active  

Date: 22-01-2026

Developer: Siddanna

PWM Integration – Update
- PWM added to the main MQTT application.
- PWM runs at a fixed frequency (25 kHz).
- Duty cycle can be changed at runtime.
- PWM signal checked on oscilloscope and working fine.
- PWM works properly along with UART, I²C, SPI (SD card), Wi-Fi, and MQTT.

Date: 29-01-2026

Developer: Siddanna

Interrupt Integration – Status Update

- Interrupt functionality integrated successfully with the main MQTT-based Wi-Fi application on SIWG917Y111MGABA.

- Configured peripheral interrupt callbacks using Silicon Labs driver APIs.

- Interrupt handling implemented from the application layer (app.c).

- Verified interrupt triggering and callback execution through UART debug logs.

Date: 01-02-2026

Developer: Siddanna

ADC_CH1 Integration – Status Update

- ADC Channel-1 integrated successfully into the main MQTT application.

- ADC configured and initialized using Silicon Labs driver APIs.

- Implemented periodic ADC sampling for stable data acquisition.

- Applied median filtering to remove noise and spike values from ADC readings.

- Filtered ADC values verified through UART debug logs.

Date: 05-02-2026

Developer: Siddanna

RGB LED Integration – Status Update

- RGB LED driver integrated into the main MQTT application.

- Used addressable RGB LED example as reference and adapted for SIWG917.

- Verified individual Red, Green, and Blue channel control.

- RGB LED operation confirmed via GPIO signaling and visual output.

Date: 09-02-2026

Developer: Siddanna

- Integrated the DAC Driver code into the main project

- Tested the DAC output on oscilloscope

- Assigned the pins as per the schematic