
# Smart Speed Detection System

## About the Project
This is my first project as an ECE student, built during my 1st semester with my teammates.

The project detects the speed of an object using two IR sensors. It calculates speed based on the time taken by the object to travel between the sensors.

The measured speed is displayed on a 16x2 LCD.

## Components Used
- Arduino Mega
- 2 IR Sensors
- 16x2 LCD Display
- I2C Module
- Red LED
- Green LED
- Buzzer
- Breadboard and Jumper Wires

## Working
1. The first IR sensor detects the object and starts the timer.
2. The second IR sensor detects the object and stops the timer.
3. The Arduino calculates the speed using distance and time.
4. The speed is displayed on the LCD.
5. The green LED indicates speed within the set limit.
6. The red LED and buzzer indicate speed above the set limit.

## What I Learned
- Arduino programming
- Connecting electronic components
- Working with IR sensors and LCD displays
- Hands-on soldering of the LCD and I2C module
- Teamwork and problem-solving

## Future Improvements
- Exploring a dedicated rain sensor for weather-based speed limits.
- Exploring an LDR or light sensor for day/night-based speed limits.

These are ideas for future development and are not implemented in the current prototype.
