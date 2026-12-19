# Quadcopter Flight Controller

A quadcopter flight controller using STM32 Black Pill.

<!--Image of drone-->
<!--Video of drone flying from YT-->

## Building the drone

## Algo overview
- Initialize objects and variables
- Loop
  - Calculate deltaTime
  - Read raw gyro data (imu.h)
  - Filter raw gyro data (lowPassFilter.h)
  - Read controller data (controller.h)
  - If controller data or gyro data isn't valid for 1.5sec, set motors to 0 and continue.
  - PID: Controller as set point and gyro as measured (pid.h)
    - Raw gyro data for PI terms.
    - Filtered gyro data for D terms.
    - Clamp PID outputs to -1 and 1.
  - Motor mixing (esc.h)
    - Clamp inputs to 0 and 1.

## Future features
- Add camera
- Show battery voltage on camera feed
- Add flight logging so you can analyze vibrations and tune better

## Wiring

| Part              | Part pin         | Black pill pin |
| ----------------- | ---------------- | -------------- |
| Receiver(FS-iA6B) | Looking at pins  |                |
|                   | Top right right  | PA10           |
|                   | Top right center | 5V             | 5V pin not at 5V if powered through ST-LINK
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
|                   | VIN              |                |
|                   | 3V3              |                |
|                   | GND              | G              |
|                   | SCL              |                |
|                   | SDA              |                |
|                   | CS               |                |
|                   | SA0              |                |
|                   | OCS              |                |
|                   | INT2             |                |
|                   | INT1             |                |
|                   | SCX              |                |
|                   | SDX              |                |
