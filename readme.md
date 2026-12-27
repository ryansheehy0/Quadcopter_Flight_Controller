# Quadcopter Flight Controller

A quadcopter flight controller using STM32 Black Pill.

<!--Image of drone-->
<!--Video of drone flying from YT-->

## Building the drone

## Algo overview in run.cpp

- Initialize objects and variables
- Loop
  - Calculate deltaTime
  - Get raw rotation rates from gyro (imu.h)
  - Filter raw rotation rates (lowPassFilter.h)
  - Read controller data (controller.h)
  - If controller data or gyro data isn't valid for 1.5sec, set all motors to 0 and continue.
  - PID: Controller as set point and filtered as measured (pid.h)
    - Raw gyro data for PI terms.
    - Filtered gyro data for D terms.
    - Clamp PID outputs to -1 and 1.
  - Motor mixing (esc.h)
    - Clamp inputs to 0 and 1.

## Future features

- Beep motors after initialization is completed
- Add camera
- Battery % in OSD
	- 4-in-1 ESC with current sensor for coulomb counting.
	- On startup, have voltmeter to know starting % of the battery.
- Add flight logging so you can analyze vibrations and tune better
- Dynamic notch filter
- Turtle mode

## Wiring

- Note: 5V pin not at 5V if powered through ST-LINK

| Part              | Part pin         | Black pill pin |
| ----------------- | ---------------- | -------------- |
| Receiver(FS-iA6B) | Looking at pins  |                |
|                   | Top right right  | PA10           |
|                   | Top right center | 5V             |
|                   | Top right left   | G              |
| Top left ESC      |                  |                |
|                   | White            | PA0            |
|                   | Red              | 5V             |
|                   | Black            | G              |
| Bottom left ESC   |                  |                |
|                   | White            | PA1            |
|                   | Red              | None           |
|                   | Black            | None           |
| Bottom right ESC  |                  |                |
|                   | White            | PA2            |
|                   | Red              | None           |
|                   | Black            | None           |
| Top right ESC     |                  |                |
|                   | White            | PA3            |
|                   | Red              | None           |
|                   | Black            | None           |
| IMU               |                  |                |
|                   | VIN              | None           |
|                   | 3V3              | 3V3            |
|                   | GND              | G              |
|                   | SCL              | PB6            |
|                   | SDA              | PB7            |
|                   | CS               | None           |
|                   | SA0              | G              |
|                   | OCS              | None           |
|                   | INT2             | None           |
|                   | INT1             | None           |
|                   | SCX              | None           |
|                   | SDX              | None           |
