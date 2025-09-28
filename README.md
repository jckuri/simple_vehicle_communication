# Simple Vehicle Communication Project 

## Vehicle Communication Modules

In this project, there are 3 different vehicle modules to represent communication in vehicle:

<img src="images/simple_vehicle_comm_project.drawio.jpeg"/>

1. **SimpleTemperatureMonitor**

   1.1. Reads the temperature value over I²C.<br/>
   1.2. Responds to LIN frames with the average temperature and current temperature.

<img src="images/simpletemperaturemonitor.drawio.jpeg"/>

2. **BatteryTemperatureVehicleModule**

   2.1. Sends temperature requests to the SimpleTemperatureMonitor over LIN.<br/>
   2.2. Responds to CAN RTR frames for the current temperature, average temperature, and current time in seconds. 

<img src="images/batterytemperaturevehicle.drawio.jpeg"/>

3. **DataLoggingVehicleModule**

   3.1. Sends CAN RTR frames to the BatteryTemperatureVehicleModule.<br/>
   3.2. Reads the CAN Data frames with the current temperature, average temperature, and current time in seconds.<br/>
   3.3. Saves the data to the SPI Flash on chip select 1.
   
<img src="images/dataloggingvehiclemodule.drawio.jpeg"/>

## Dependencies

You need to use the operative system Ubuntu.

Perhaps you need to install these dependencies:

```
sudo apt update
sudo apt install -y \
  build-essential cmake pkg-config gdb valgrind clang-format \
  libi2c-dev i2c-tools \
  can-utils libsocketcan-dev \
  libspi-dev spi-tools 
```

## Directories

```
.
├── BUILD
│   ├── CMakeFiles
│   ├── BatteryTemperatureVehicleModule
│   ├── CMakeCache.txt
│   ├── cmake_install.cmake
│   ├── DataLoggingVehicleModule
│   ├── Makefile
│   └── SimpleSensorMonitor
├── hardware_simulation
│   ├── build
│   │   ├── CMakeFiles
│   │   ├── CMakeCache.txt
│   │   ├── cmake_install.cmake
│   │   ├── libhardware.so
│   │   └── Makefile
│   ├── include
│   │   ├── CAN.h
│   │   ├── I2C.h
│   │   ├── LIN.h
│   │   └── SPI.h
│   ├── source
│   │   ├── CAN.cpp
│   │   ├── I2C.cpp
│   │   ├── LIN.cpp
│   │   └── SPI.cpp
│   └── CMakeLists.txt
├── BatteryTemperatureVehicleModule.cpp
├── CMakeLists.txt
├── DataLoggingVehicleModule.cpp
├── hardware_configuration.h
├── README.md
└── SimpleSensorMonitor.cpp
```

## Running the project

To build the hardware simulation:

```
cd hardware_simulation/
make clean; cmake ..; make
```

To build the project:

```
cd BUILD/
make clean; cmake ..; make
```

## Project Instructions

To run the vehicle communication modules, cd into the `BUILD` directory:

```
cd BUILD/
```

To run the SimpleSensorMonitor, open a new terminal and run this command:

```
./SimpleSensorMonitor
```

To run the BatteryTemperatureVehicleModule, open a new terminal and run this command:

```
./BatteryTemperatureVehicleModule
```

To run the DataLoggingVehicleModule, open a new terminal and run this command:

```
./DataLoggingVehicleModule
```

## Running Examples

```
./SimpleSensorMonitor 
I2C Initialized.
LIN Initialized.
Counter: 1, ADC Temperature: 59° C, Average Temperature: 59° C, Log: [ 59 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 ]
Counter: 2, ADC Temperature: 60° C, Average Temperature: 59° C, Log: [ 59 60 0 0 0 0 0 0 0 0 0 0 0 0 0 0 ]
Counter: 3, ADC Temperature: 60° C, Average Temperature: 59° C, Log: [ 59 60 60 0 0 0 0 0 0 0 0 0 0 0 0 0 ]
Counter: 4, ADC Temperature: 59° C, Average Temperature: 59° C, Log: [ 59 60 60 59 0 0 0 0 0 0 0 0 0 0 0 0 ]
Counter: 5, ADC Temperature: 59° C, Average Temperature: 59° C, Log: [ 59 60 60 59 59 0 0 0 0 0 0 0 0 0 0 0 ]
[LIN sent] Average Temperature: 59° C
[LIN sent] Current Temperature: 59° C
[LIN sent] Average Temperature: 59° C
[LIN sent] Current Temperature: 59° C
Counter: 6, ADC Temperature: 59° C, Average Temperature: 59° C, Log: [ 59 60 60 59 59 59 0 0 0 0 0 0 0 0 0 0 ]
[LIN sent] Average Temperature: 59° C
[LIN sent] Current Temperature: 59° C
[LIN sent] Average Temperature: 59° C
[LIN sent] Current Temperature: 59° C
Counter: 7, ADC Temperature: 59° C, Average Temperature: 59° C, Log: [ 59 60 60 59 59 59 59 0 0 0 0 0 0 0 0 0 ]
[LIN sent] Average Temperature: 59° C
[LIN sent] Current Temperature: 59° C
[LIN sent] Average Temperature: 59° C
[LIN sent] Current Temperature: 59° C
Counter: 8, ADC Temperature: 59° C, Average Temperature: 59° C, Log: [ 59 60 60 59 59 59 59 59 0 0 0 0 0 0 0 0 ]
[LIN sent] Average Temperature: 59° C
[LIN sent] Current Temperature: 59° C
[LIN sent] Average Temperature: 59° C
[LIN sent] Current Temperature: 59° C
Counter: 9, ADC Temperature: 59° C, Average Temperature: 59° C, Log: [ 59 60 60 59 59 59 59 59 59 0 0 0 0 0 0 0 ]
[LIN sent] Average Temperature: 59° C
[LIN sent] Current Temperature: 59° C
[LIN sent] Average Temperature: 59° C
[LIN sent] Current Temperature: 59° C
Counter: 10, ADC Temperature: 59° C, Average Temperature: 59° C, Log: [ 59 60 60 59 59 59 59 59 59 59 0 0 0 0 0 0 ]
[LIN sent] Average Temperature: 59° C
[LIN sent] Current Temperature: 59° C
[LIN sent] Average Temperature: 59° C
[LIN sent] Current Temperature: 59° C
Counter: 11, ADC Temperature: 59° C, Average Temperature: 59° C, Log: [ 59 60 60 59 59 59 59 59 59 59 59 0 0 0 0 0 ]
[LIN sent] Average Temperature: 59° C
[LIN sent] Current Temperature: 59° C
[LIN sent] Average Temperature: 59° C
[LIN sent] Current Temperature: 59° C
Counter: 12, ADC Temperature: 59° C, Average Temperature: 59° C, Log: [ 59 60 60 59 59 59 59 59 59 59 59 59 0 0 0 0 ]
[LIN sent] Average Temperature: 59° C
[LIN sent] Current Temperature: 59° C
[LIN sent] Average Temperature: 59° C
[LIN sent] Current Temperature: 59° C
Counter: 13, ADC Temperature: 59° C, Average Temperature: 59° C, Log: [ 59 60 60 59 59 59 59 59 59 59 59 59 59 0 0 0 ]
[LIN sent] Average Temperature: 59° C
[LIN sent] Current Temperature: 59° C
[LIN sent] Average Temperature: 59° C
[LIN sent] Current Temperature: 59° C
Counter: 14, ADC Temperature: 59° C, Average Temperature: 59° C, Log: [ 59 60 60 59 59 59 59 59 59 59 59 59 59 59 0 0 ]
[LIN sent] Average Temperature: 59° C
[LIN sent] Current Temperature: 59° C
[LIN sent] Average Temperature: 59° C
[LIN sent] Current Temperature: 59° C
Counter: 15, ADC Temperature: 59° C, Average Temperature: 59° C, Log: [ 59 60 60 59 59 59 59 59 59 59 59 59 59 59 59 0 ]
[LIN sent] Average Temperature: 59° C
[LIN sent] Current Temperature: 59° C
[LIN sent] Average Temperature: 59° C
[LIN sent] Current Temperature: 59° C
Counter: 16, ADC Temperature: 59° C, Average Temperature: 59° C, Log: [ 59 60 60 59 59 59 59 59 59 59 59 59 59 59 59 59 ]
[LIN sent] Average Temperature: 59° C
[LIN sent] Current Temperature: 59° C
[LIN sent] Average Temperature: 59° C
[LIN sent] Current Temperature: 59° C
Counter: 17, ADC Temperature: 60° C, Average Temperature: 59° C, Log: [ 60 60 60 59 59 59 59 59 59 59 59 59 59 59 59 59 ]
[LIN sent] Average Temperature: 59° C
[LIN sent] Current Temperature: 60° C
[LIN sent] Average Temperature: 59° C
[LIN sent] Current Temperature: 60° C
Counter: 18, ADC Temperature: 60° C, Average Temperature: 59° C, Log: [ 60 60 60 59 59 59 59 59 59 59 59 59 59 59 59 59 ]
[LIN sent] Average Temperature: 59° C
[LIN sent] Current Temperature: 60° C
[LIN sent] Average Temperature: 59° C
[LIN sent] Current Temperature: 60° C
Counter: 19, ADC Temperature: 60° C, Average Temperature: 59° C, Log: [ 60 60 60 59 59 59 59 59 59 59 59 59 59 59 59 59 ]
[LIN sent] Average Temperature: 59° C
[LIN sent] Current Temperature: 60° C
[LIN sent] Average Temperature: 59° C
[LIN sent] Current Temperature: 60° C
Counter: 20, ADC Temperature: 60° C, Average Temperature: 59° C, Log: [ 60 60 60 60 59 59 59 59 59 59 59 59 59 59 59 59 ]
[LIN sent] Average Temperature: 59° C
[LIN sent] Current Temperature: 60° C
[LIN sent] Average Temperature: 59° C
[LIN sent] Current Temperature: 60° C
Counter: 21, ADC Temperature: 60° C, Average Temperature: 59° C, Log: [ 60 60 60 60 60 59 59 59 59 59 59 59 59 59 59 59 ]
...
```

```
./BatteryTemperatureVehicleModule 
LIN Initialized.
CAN Initialized.
CAN protocol started on port 9000
[LIN received] Average Temperature: 59° C
[LIN received] Current Temperature: 59° C
[LIN received] Average Temperature: 59° C
[LIN received] Current Temperature: 59° C
[LIN received] Average Temperature: 59° C
[LIN received] Current Temperature: 59° C
[LIN received] Average Temperature: 59° C
[LIN received] Current Temperature: 59° C
[LIN received] Average Temperature: 59° C
[LIN received] Current Temperature: 59° C
[LIN received] Average Temperature: 59° C
[LIN received] Current Temperature: 59° C
[CAN sent] RTR current temperature: 59° C
[CAN sent] RTR time: -> 1759086788 seconds, 2025-09-28 14:13:08
[LIN received] Average Temperature: 59° C
[LIN received] Current Temperature: 59° C
[CAN sent] RTR average temperature: 59° C
[CAN sent] RTR current temperature: 59° C
[CAN sent] RTR time: -> 1759086789 seconds, 2025-09-28 14:13:09
[LIN received] Average Temperature: 59° C
[LIN received] Current Temperature: 59° C
[CAN sent] RTR average temperature: 59° C
[CAN sent] RTR current temperature: 59° C
[CAN sent] RTR time: -> 1759086789 seconds, 2025-09-28 14:13:09
[LIN received] Average Temperature: 59° C
[LIN received] Current Temperature: 59° C
[CAN sent] RTR average temperature: 59° C
[CAN sent] RTR current temperature: 59° C
[CAN sent] RTR time: -> 1759086790 seconds, 2025-09-28 14:13:10
[LIN received] Average Temperature: 59° C
[LIN received] Current Temperature: 59° C
[CAN sent] RTR average temperature: 59° C
[CAN sent] RTR current temperature: 59° C
[CAN sent] RTR time: -> 1759086790 seconds, 2025-09-28 14:13:10
[LIN received] Average Temperature: 59° C
[LIN received] Current Temperature: 59° C
[CAN sent] RTR average temperature: 59° C
[CAN sent] RTR current temperature: 59° C
[CAN sent] RTR time: -> 1759086791 seconds, 2025-09-28 14:13:11
[LIN received] Average Temperature: 59° C
[LIN received] Current Temperature: 59° C
[CAN sent] RTR average temperature: 59° C
[CAN sent] RTR current temperature: 59° C
[CAN sent] RTR time: -> 1759086791 seconds, 2025-09-28 14:13:11
[LIN received] Average Temperature: 59° C
[LIN received] Current Temperature: 59° C
[CAN sent] RTR average temperature: 59° C
[CAN sent] RTR current temperature: 59° C
[CAN sent] RTR time: -> 1759086792 seconds, 2025-09-28 14:13:12
[LIN received] Average Temperature: 59° C
[LIN received] Current Temperature: 59° C
[CAN sent] RTR average temperature: 59° C
[CAN sent] RTR current temperature: 59° C
[CAN sent] RTR time: -> 1759086792 seconds, 2025-09-28 14:13:12
[LIN received] Average Temperature: 59° C
[LIN received] Current Temperature: 59° C
[CAN sent] RTR average temperature: 59° C
[CAN sent] RTR current temperature: 59° C
[CAN sent] RTR time: -> 1759086793 seconds, 2025-09-28 14:13:13
[LIN received] Average Temperature: 59° C
[LIN received] Current Temperature: 59° C
[CAN sent] RTR average temperature: 59° C
[CAN sent] RTR current temperature: 59° C
[CAN sent] RTR time: -> 1759086793 seconds, 2025-09-28 14:13:13
[LIN received] Average Temperature: 59° C
[LIN received] Current Temperature: 59° C
[CAN sent] RTR average temperature: 59° C
[CAN sent] RTR current temperature: 59° C
[CAN sent] RTR time: -> 1759086794 seconds, 2025-09-28 14:13:14
[LIN received] Average Temperature: 59° C
[LIN received] Current Temperature: 59° C
[CAN sent] RTR average temperature: 59° C
[CAN sent] RTR current temperature: 59° C
[CAN sent] RTR time: -> 1759086794 seconds, 2025-09-28 14:13:14
[LIN received] Average Temperature: 59° C
[LIN received] Current Temperature: 59° C
[CAN sent] RTR average temperature: 59° C
[CAN sent] RTR current temperature: 59° C
[CAN sent] RTR time: -> 1759086795 seconds, 2025-09-28 14:13:15
[LIN received] Average Temperature: 59° C
[LIN received] Current Temperature: 59° C
[CAN sent] RTR average temperature: 59° C
[CAN sent] RTR current temperature: 59° C
[CAN sent] RTR time: -> 1759086795 seconds, 2025-09-28 14:13:15
[LIN received] Average Temperature: 59° C
[LIN received] Current Temperature: 59° C
[CAN sent] RTR average temperature: 59° C
[CAN sent] RTR current temperature: 59° C
[CAN sent] RTR time: -> 1759086796 seconds, 2025-09-28 14:13:16
[LIN received] Average Temperature: 59° C
[LIN received] Current Temperature: 59° C
[CAN sent] RTR average temperature: 59° C
[CAN sent] RTR current temperature: 59° C
[CAN sent] RTR time: -> 1759086796 seconds, 2025-09-28 14:13:16
[LIN received] Average Temperature: 59° C
[LIN received] Current Temperature: 59° C
[CAN sent] RTR average temperature: 59° C
[CAN sent] RTR current temperature: 59° C
[CAN sent] RTR time: -> 1759086797 seconds, 2025-09-28 14:13:17
[LIN received] Average Temperature: 59° C
[LIN received] Current Temperature: 59° C
[CAN sent] RTR average temperature: 59° C
[CAN sent] RTR current temperature: 59° C
[CAN sent] RTR time: -> 1759086797 seconds, 2025-09-28 14:13:17
[LIN received] Average Temperature: 59° C
[LIN received] Current Temperature: 60° C
[CAN sent] RTR average temperature: 59° C
[CAN sent] RTR current temperature: 60° C
[CAN sent] RTR time: -> 1759086798 seconds, 2025-09-28 14:13:18
[LIN received] Average Temperature: 59° C
[LIN received] Current Temperature: 60° C
[CAN sent] RTR average temperature: 59° C
[CAN sent] RTR current temperature: 60° C
[CAN sent] RTR time: -> 1759086798 seconds, 2025-09-28 14:13:18
[LIN received] Average Temperature: 59° C
[LIN received] Current Temperature: 60° C
[CAN sent] RTR average temperature: 59° C
[CAN sent] RTR current temperature: 60° C
[CAN sent] RTR time: -> 1759086799 seconds, 2025-09-28 14:13:19
[LIN received] Average Temperature: 59° C
[LIN received] Current Temperature: 60° C
[CAN sent] RTR average temperature: 59° C
[CAN sent] RTR current temperature: 60° C
[CAN sent] RTR time: -> 1759086799 seconds, 2025-09-28 14:13:19
[LIN received] Average Temperature: 59° C
[LIN received] Current Temperature: 60° C
[CAN sent] RTR average temperature: 59° C
[CAN sent] RTR current temperature: 60° C
[CAN sent] RTR time: -> 1759086800 seconds, 2025-09-28 14:13:20
[LIN received] Average Temperature: 59° C
[LIN received] Current Temperature: 60° C
[CAN sent] RTR average temperature: 59° C
[CAN sent] RTR current temperature: 60° C
[CAN sent] RTR time: -> 1759086800 seconds, 2025-09-28 14:13:20
[LIN received] Average Temperature: 59° C
[LIN received] Current Temperature: 60° C
[LIN received] Average Temperature: 59° C
[LIN received] Current Temperature: 60° C
[CAN sent] RTR average temperature: 59° C
[CAN sent] RTR current temperature: 60° C
[CAN sent] RTR time: -> 1759086801 seconds, 2025-09-28 14:13:21
...
```

```
./DataLoggingVehicleModule 
SPI initialized.
CAN initialized.
CAN protocol started on port 9001
[CAN received] current temperature: 59° C
[CAN received] TIME: 1759087099 seconds, 2025-09-28 14:18:19
[CAN sent] RTR frames.
[CAN received] average temperature: 59° C
[CAN received] current temperature: 59° C
[CAN received] TIME: 1759087099 seconds, 2025-09-28 14:18:19
[CAN sent] RTR frames.
[CAN received] average temperature: 59° C
[CAN received] current temperature: 59° C
[CAN received] TIME: 1759087100 seconds, 2025-09-28 14:18:20
[CAN sent] RTR frames.
[CAN received] average temperature: 59° C
[CAN received] current temperature: 59° C
[CAN received] TIME: 1759087100 seconds, 2025-09-28 14:18:20
[CAN sent] RTR frames.
[CAN received] average temperature: 59° C
[CAN received] current temperature: 59° C
[CAN received] TIME: 1759087101 seconds, 2025-09-28 14:18:21
[CAN sent] RTR frames.
[CAN received] average temperature: 59° C
[CAN received] current temperature: 59° C
[CAN received] TIME: 1759087101 seconds, 2025-09-28 14:18:21
[CAN sent] RTR frames.
[CAN received] average temperature: 59° C
[CAN received] current temperature: 59° C
[CAN received] TIME: 1759087102 seconds, 2025-09-28 14:18:22
[CAN sent] RTR frames.
[CAN received] average temperature: 59° C
[CAN received] current temperature: 59° C
[CAN received] TIME: 1759087102 seconds, 2025-09-28 14:18:22
[CAN sent] RTR frames.
[CAN received] average temperature: 59° C
[CAN received] current temperature: 59° C
[CAN received] TIME: 1759087103 seconds, 2025-09-28 14:18:23
[CAN sent] RTR frames.
[CAN received] average temperature: 59° C
[CAN received] current temperature: 59° C
[CAN received] TIME: 1759087103 seconds, 2025-09-28 14:18:23
[CAN sent] RTR frames.
[CAN received] average temperature: 59° C
[CAN received] current temperature: 59° C
[CAN received] TIME: 1759087104 seconds, 2025-09-28 14:18:24
[CAN sent] RTR frames.
[CAN received] average temperature: 59° C
[CAN received] current temperature: 59° C
[CAN received] TIME: 1759087104 seconds, 2025-09-28 14:18:24
[CAN sent] RTR frames.
[CAN received] average temperature: 59° C
[CAN received] current temperature: 59° C
[CAN received] TIME: 1759087105 seconds, 2025-09-28 14:18:25
[CAN sent] RTR frames.
[CAN received] average temperature: 59° C
[CAN received] current temperature: 59° C
[CAN received] TIME: 1759087105 seconds, 2025-09-28 14:18:25
[CAN sent] RTR frames.
[CAN received] average temperature: 59° C
[CAN received] current temperature: 59° C
[CAN received] TIME: 1759087106 seconds, 2025-09-28 14:18:26
[CAN sent] RTR frames.
[CAN received] average temperature: 59° C
[CAN received] current temperature: 59° C
[CAN received] TIME: 1759087106 seconds, 2025-09-28 14:18:26
[CAN sent] RTR frames.
[CAN received] average temperature: 59° C
[CAN received] current temperature: 59° C
[CAN received] TIME: 1759087107 seconds, 2025-09-28 14:18:27
[CAN sent] RTR frames.
[CAN received] average temperature: 59° C
[CAN received] current temperature: 59° C
[CAN received] TIME: 1759087107 seconds, 2025-09-28 14:18:27
[CAN sent] RTR frames.
[CAN received] average temperature: 59° C
[CAN received] current temperature: 59° C
[CAN received] TIME: 1759087108 seconds, 2025-09-28 14:18:28
[CAN sent] RTR frames.
[CAN received] average temperature: 59° C
[CAN received] current temperature: 59° C
[CAN received] TIME: 1759087108 seconds, 2025-09-28 14:18:28
[CAN sent] RTR frames.
[CAN received] average temperature: 59° C
[CAN received] current temperature: 59° C
[CAN received] TIME: 1759087109 seconds, 2025-09-28 14:18:29
[CAN sent] RTR frames.
[CAN received] average temperature: 59° C
[CAN received] current temperature: 59° C
[CAN received] TIME: 1759087109 seconds, 2025-09-28 14:18:29
[CAN sent] RTR frames.
[CAN received] average temperature: 59° C
[CAN received] current temperature: 59° C
[CAN received] TIME: 1759087110 seconds, 2025-09-28 14:18:30
[CAN sent] RTR frames.
[CAN received] average temperature: 59° C
[CAN received] current temperature: 59° C
[CAN received] TIME: 1759087110 seconds, 2025-09-28 14:18:30
[CAN sent] RTR frames.
[CAN received] average temperature: 59° C
[CAN received] current temperature: 59° C
[CAN received] TIME: 1759087111 seconds, 2025-09-28 14:18:31
[CAN sent] RTR frames.
[CAN received] average temperature: 59° C
[CAN received] current temperature: 59° C
[CAN received] TIME: 1759087111 seconds, 2025-09-28 14:18:31
[CAN sent] RTR frames.
[CAN received] average temperature: 59° C
[CAN received] current temperature: 59° C
[CAN received] TIME: 1759087112 seconds, 2025-09-28 14:18:32
[CAN sent] RTR frames.
[CAN received] average temperature: 59° C
[CAN received] current temperature: 59° C
[CAN received] TIME: 1759087112 seconds, 2025-09-28 14:18:32
[CAN sent] RTR frames.
[CAN received] average temperature: 59° C
[CAN received] current temperature: 59° C
[CAN received] TIME: 1759087113 seconds, 2025-09-28 14:18:33
[CAN sent] RTR frames.
[CAN received] average temperature: 59° C
[CAN received] current temperature: 59° C
[CAN received] TIME: 1759087113 seconds, 2025-09-28 14:18:33
[CAN sent] RTR frames.
[CAN received] average temperature: 59° C
[CAN received] current temperature: 59° C
[CAN received] TIME: 1759087114 seconds, 2025-09-28 14:18:34
[CAN sent] RTR frames.
[CAN received] average temperature: 59° C
[CAN received] current temperature: 59° C
[CAN received] TIME: 1759087114 seconds, 2025-09-28 14:18:34
[CAN sent] RTR frames.
[CAN received] average temperature: 59° C
[CAN received] current temperature: 59° C
[CAN received] TIME: 1759087115 seconds, 2025-09-28 14:18:35
[CAN sent] RTR frames.
[FLASH] Writing page 0 with 64 bytes. Total pages: 64
[CAN received] average temperature: 59° C
[CAN received] current temperature: 59° C
[CAN received] TIME: 1759087116 seconds, 2025-09-28 14:18:36
[CAN sent] RTR frames.
...
```

## License

This project is based on starter code provided by [Udacity](https://www.udacity.com/) as part of the online course.  
The starter materials are © Udacity and are used here under Udacity’s Terms of Use for educational purposes.  

All modifications, extensions, and additional code are © 2025 **Juan Kuri** and are licensed under the [MIT License](./LICENSE).
