# Radiator mod 

## Description
This module for old heaters is supposed to increase heat exchange moving more air through the system.
A temperature sensor is reading the temp of the radiator in regular intervals. If it goes beyond a threshhold, the fans switch on and regularly check if the radiators are still heating. The project ist run by an ESP32. 

## Setup
### Dependencies

 - Install the arduino CLI
 ``` bash
curl -fsSL https://raw.githubusercontent.com/arduino/arduino-cli/master/install.sh | sh
sudo mv bin/arduino-cli /usr/local/bin/
```
 - More dependencies
``` bash
sudo dnf install git minicom make clang clang-tools-extra
```

 - Config CLI
``` bash
arduino-cli config init
```

 - Install board(Esp32)
``` bash
arduino-cli core update-index
arduino-cli core install esp32:esp32
```

 - Compile and flash
    - Detect your board -> returns serial port
    ```bash
    arduino-cli board list
    ```
    - Compile code
    ```bash
    arduino-cli compile --fqbn esp32:esp32:esp32 radiator_mod
    ```
    - Flash MCU
    ```bash
    arduino-cli upload -p <serial port> --fqbn esp32:esp32:esp32 <repository>
    ```
    - View Monitor
    minicom -D <serialport> -b <baud rate>
    ```bash
    minicom -D /dev/ttyUSB0 -b 9600

    ```
