# 🚦 Arduino Traffic Light with Pedestrian Button & 7-Segment Display

🎥 [Showcase Video](https://www.youtube.com/watch?v=pPXhEikjjhY)

## Overview

This project simulates a traffic light system with: - Traffic lights for
cars (red, yellow, green) - Pedestrian lights (red, green) - Push button
for pedestrian request - 1-digit 7-segment display showing countdown

It is implemented using an Arduino Mega 2560 (other Arduino boards with
the same pins can also be used).

## Features

-   Default state: cars always have green, pedestrians have red
-   Pedestrian button triggers a full traffic light sequence
-   Countdown shown on a 7-segment display (5161AS)
-   Simple and clear wiring for easy reproduction

## Hardware Requirements

-   Arduino Mega 2560
-   5 × LEDs (3 for cars, 2 for pedestrians)
-   5 × 220 Ω resistors for LEDs
-   8 × 220 Ω resistors for 7-segment display
-   1 × Push button
-   1 × 7-segment display (5161AS, common cathode/anode)
-   Breadboard and jumper wires

## Wiring Schematic

📄 [Download Traffic Light Wiring Schematic
(PDF)](Traffic_Light_Wiring_Schematic.pdf)

## How It Works

-   By default, cars always have green and pedestrians have red.
-   When the pedestrian presses the button, the sequence starts:
    -   Cars switch to yellow and then red.
    -   Pedestrians get green and a countdown appears on the 7-segment
        display.
    -   After the countdown, pedestrians return to red and cars get
        green again.
-   The system remains green for cars until the button is pressed again.

## Code

The full Arduino code is available in `traffic_light.ino`.

## Power and Ground

-   All GND connections must be tied together
-   Arduino can be powered via USB cable or an external 5V adapter
