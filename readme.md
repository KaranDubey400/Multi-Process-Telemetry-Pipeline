# Vehicle Telemetry & Analysis System

This subsystem handles the generation, real-time monitoring, and post-simulation analysis of vehicle data. It utilizes POSIX Shared Memory for low-latency updates and binary file logging for historical data processing.



## 🛰️ Subsystem Components

* **Generator (`generator.c`)**: Acts as the data producer. It updates the `VehicleData` structure in shared memory and logs telemetry frames to a binary file (`telemetry.bin`) at a fixed frequency of 10Hz.
* **Monitor (`monitor.c`)**: A real-time visualization tool using `ncurses`. It attaches to the shared memory segment to display live speed, RPM, fuel, and coordinate data without interfering with the generator.
* **Analyzer (`analyzer.c`)**: A post-processing utility that reads the `telemetry.bin` file. It calculates critical statistics such as maximum speed, total distance traveled, and average fuel consumption.
* **Telemetry Header (`telemetry.h`)**: Defines the unified `VehicleData` structure and shared memory constants (`SHM_NAME`) used across all processes.

##  Data Structures

The system tracks the following metrics within the `VehicleData` struct:
* **Dynamics**: Speed (m/s), RPM, and Gear.
* **Positioning**: X and Y coordinates (meters).
* **Consumables**: Fuel level (liters).
* **Status**: Engine state (Boolean).

##  Build and Run

### Compilation
Compile the telemetry suite using `gcc`:

```bash
# Compile the components
gcc generator.c -o generator -lrt -lpthread
gcc monitor.c -o monitor -lncurses -lrt
gcc analyzer.c -o analyzer -lm
