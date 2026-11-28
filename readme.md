# Quadcopter Flight Controller
A quadcopter flight controller using STM32 Black Pill.

<!--Image of drone-->
<!--Video of drone flying from YT-->

## Building the drone

## Algo overview
- Create objects and variables
- Loop
	- Calculate deltaTime
	- Read raw gyro data and calculate filtered gyro data
	- Read controller data
	- If controller data or gyro data isn't valid for 1.5sec, set motors to 0.
	- PID: Controller data as set point and gyro data as measured.
		- Raw gyro data for PI terms.
		- Filtered gyro data for D terms.
		- Clamp PID outputs to -1 and 1.
	- Motor mixing
		- Clamp inputs to 0 and 1.
		
## Future features
- Add camera
- Show battery voltage on camera feed
- Stabilized mode
- When controller disconnects, hover in place and slowly decrease throttle.
- Change controller to use an interrupt instead of getting the data each cycle.
- Prop guards
- Further range
