# MultiSensor Control System (Arduino)

This Arduino project allows users to switch between multiple sensor modules and control systems via the serial monitor. It supports an LCD for temperature/humidity/distance display, a servo motor, an LDR-controlled LED, and an RGB light controller using a button.



## Components Used

- Arduino Uno
- DHT11 temperature & humidity sensor
- Ultrasonic sensor (HC-SR04)
- 16x2 I2C LCD display
- LDR
- Potentiometer
- Servo motor
- Push button
- RGB LEDs (green & red)
- Misc. resistors, jumper wires, breadboard


  
## Features

### Mode Switching via Serial
Send commands through the serial monitor to switch between modes:
- `lcd`: Displays temperature, humidity, and distance on the LCD
- `servo`: Controls a servo based on a potentiometer
- `ldr`: Reads light levels and turns an LED on/off
- `rgb`: Button toggles between off/green/red LEDs
- `off`: Turns everything off



## Pin Configuration

| Component        | Pin           |
|------------------|---------------|
| DHT11            | 2             |
| Ultrasonic TRIG  | 9             |
| Ultrasonic ECHO  | 10            |
| LDR              | A0            |
| LED (for LDR)    | 4             |
| Potentiometer    | A5            |
| Servo Motor      | 3             |
| Push Button      | 8             |
| Green LED        | 7             |
| Red LED          | 6             |
| LCD I2C Address  | 0x27 (16x2)   |



## How to Use

1. Upload the sketch to your Arduino board.
2. Open the **Serial Monitor** at `9600 baud`.
3. Type one of the following commands to activate a mode:
   - `lcd`
   - `servo`
   - `ldr`
   - `rgb`
   - `off`
4. Observe the behavior change in real time ;)



## Breadboard Setup
![Image](https://github.com/user-attachments/assets/249cc9e5-304f-4ca5-a31b-14222aa097dd)

## Notes

- Make sure all sensors and modules are connected properly before powering the Arduino.
- The button in `rgb` mode toggles through 3 states: all off, green on, red on.
