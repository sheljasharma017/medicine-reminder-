# Medicine Reminder (simulation)

A simple medicine reminder that works without a smartphone. It is a beginner learning project, built in the Wokwi simulator.

**Try it:** https://wokwi.com/projects/484747757188689921

![Screen showing Taken dose 1](Screenshot%202026-12-30%20094020.png)

## Problem
People who take medicine every day can forget a dose, and not everyone uses a smartphone. This project explores whether a small standalone device can help.

## How it works
1. The user enters up to 5 daily dose times on a computer.
2. A clock module (DS1307) keeps track of the time.
3. At dose time, an LED lights, a buzzer sounds and the screen says which dose to take.
4. Pressing the button records the dose as "Taken".
5. Without a press, it is recorded as "Missed".
6. The schedule is stored in EEPROM, so it can be kept when the board is reset.

## Parts
Arduino Uno, 16x2 I2C LCD, DS1307 clock, LED, 1 kΩ resistor, buzzer, push button

## Wiring
| Part | Arduino pin |
|---|---|
| LED (through resistor) | 8 and GND |
| Buzzer | 9 and GND |
| Button | 2 and GND |
| LCD and clock: SDA | A4 |
| LCD and clock: SCL | A5 |
| LCD and clock: power | 5V and GND |

## Libraries
LiquidCrystal I2C, RTClib

## Tests
| Test | Expected | Result |
|---|---|---|
| Press button during alarm | Taken | Passed |
| Do not press | Missed | passed |
| Reset the board | Schedule kept | passed |

## A design problem I fixed
In an early version, holding the button down before the alarm could record the dose as taken. The code now counts only a new press.

## Limitations
- A button press does not prove the medicine was taken.
- A person who cannot see or hear well may miss the alarm.
- A computer is needed to set the schedule.
- Family members are not told about a missed dose.
- Dose times after 23:40 are not allowed.
- Days missed completely while powered off are not reported.


This is a simulation for learning and is not for real medical use.
