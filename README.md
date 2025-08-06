# MultiSensor Control System (Arduino)

this arduino project allows users to switch between multiple sensor modules and control systems via the serial monitor. it supports an LCD for temperature/humidity/distance display, a servo motor, an LDR-controlled LED, and an RGB light controller using a button



## Components Used

- arduino Uno
- DHT11 temperature & humidity sensor
- ultrasonic sensor (HC-SR04)
- 16x2 I2C LCD display
- LDR
- potentiometer
- servo motor
- push button
- RGB LEDs (green & red)
- misc. resistors, jumper wires, breadboard


  
## Features

### Mode Switching via Serial
send commands through the serial monitor to switch between modes:
- `lcd`: displays temperature, humidity, and distance on the LCD
- `servo`: controls a servo based on a potentiometer
- `ldr`: reads light levels and turns an LED on/off
- `rgb`: button toggles between off/green/red LEDs
- `off`: turns everything off



## Pin Configuration

| Component        | Pin           |
|------------------|---------------|
| DHT11            | 2             |
| ultrasonic TRIG  | 9             |
| ultrasonic ECHO  | 10            |
| LDR              | A0            |
| LED (for LDR)    | 4             |
| potentiometer    | A5            |
| servo motor      | 3             |
| push button      | 8             |
| green LED        | 7             |
| red LED          | 6             |
| LCD I2C address  | 0x27 (16x2)   |



## How to Use

1. upload the sketch to your Arduino board
2. open the serial monitor at `9600 baud`
3. type one of the following commands to activate a mode:
   - `lcd`
   - `servo`
   - `ldr`
   - `rgb`
   - `off`
4. observe the behavior change in real time ;)



## Breadboard Setup
![Image](https://github.com/user-attachments/assets/249cc9e5-304f-4ca5-a31b-14222aa097dd)

## Notes

- make sure all sensors and modules are connected properly before powering the arduino
- the button in `rgb` mode toggles through 3 states: all off, green on, red on
