# Ultrasonic Parking Sensor

A beginner-friendly Arduino project that measures distance using an HC-SR04 ultrasonic sensor and gives real-time feedback through an RGB LED and buzzer. As an object gets closer, the LED changes color and the buzzer beeps faster — just like a real parking sensor in a car.

-----

## Demo

|Distance   |LED Color|Buzzer    |Serial Monitor|
|-----------|---------|----------|--------------|
|Over 40 cm |🟢 Green  |Silent    |`Clear`       |
|20 – 40 cm |🟡 Yellow |Slow beep |`Close`       |
|10 – 20 cm |🟠 Orange |Fast beep |`Very close`  |
|Under 10 cm|🔴 Red    |Rapid fire|`STOP!`       |

-----

## Try it in Wokwi (no hardware needed)

Simulate this project directly in your browser — no Arduino required.

👉 Open [wokwi.com](https://wokwi.com) → New Project → Arduino Uno → paste the files below.

-----

## Hardware Required

|Component                |Quantity|
|-------------------------|--------|
|Arduino UNO              |1       |
|HC-SR04 Ultrasonic Sensor|1       |
|RGB LED (common cathode) |1       |
|Passive Buzzer           |1       |
|Jumper wires             |~12     |
|USB-B cable              |1       |

-----

## Wiring

### HC-SR04 → Arduino

|HC-SR04 Pin|Arduino Pin|
|-----------|-----------|
|VCC        |5V         |
|GND        |GND        |
|Trig       |Pin 9      |
|Echo       |Pin 10     |

### RGB LED → Arduino

|RGB LED Pin|Arduino Pin|
|-----------|-----------|
|R          |Pin 3      |
|G          |Pin 5      |
|B          |Pin 6      |
|COM (GND)  |GND        |

### Buzzer → Arduino

|Buzzer Pin|Arduino Pin|
|----------|-----------|
|+         |Pin 8      |
|–         |GND        |

-----

## Files

```
ultrasonic-parking-sensor/
├── sketch.ino       ← Arduino code (paste into Wokwi or Arduino IDE)
├── diagram.json     ← Wokwi wiring diagram
└── README.md        ← This file
```

-----

## How It Works

1. The Arduino sends a short pulse from the **Trig** pin
1. The HC-SR04 emits an ultrasonic burst and listens for the echo
1. The **Echo** pin goes HIGH for however long the sound takes to bounce back
1. The Arduino calculates distance using: `distance = (duration × 0.0343) / 2`
1. Based on the distance, it sets the RGB LED color and buzzer beep interval
1. The `handleBeep()` function uses `millis()` instead of `delay()` so the buzzer timing stays accurate while the sensor keeps reading

-----

## How to Run

### Option A — Wokwi (browser simulation)

1. Go to [wokwi.com](https://wokwi.com) → New Project → Arduino Uno
1. Paste `sketch.ino` into the code editor
1. Click the `diagram.json` tab and paste the wiring file
1. Hit **Play**, open the Serial Monitor, click the sensor and drag the distance slider

### Option B — Real hardware

1. Wire up the components as shown in the wiring table above
1. Open [Arduino IDE](https://www.arduino.cc/en/software)
1. Paste `sketch.ino` and click **Upload**
1. Open Serial Monitor (Tools → Serial Monitor, baud rate 9600)
1. Move your hand in front of the sensor

-----

## Code Overview

```cpp
// Measure distance
float measureDistance() {
  digitalWrite(TRIG, LOW);  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  long duration = pulseIn(ECHO, HIGH, 30000);
  if (duration == 0) return -1;
  return (duration * 0.0343) / 2.0;
}

// Non-blocking buzzer using millis()
void handleBeep() {
  if (beepInterval == 0) { digitalWrite(BUZZ, LOW); return; }
  if (millis() - lastBeep >= beepInterval) {
    beepState = !beepState;
    digitalWrite(BUZZ, beepState);
    lastBeep = millis();
  }
}
```

-----

## Parts From Keyestudio Inventory

This project uses components from the Keyestudio robotics inventory:

- **KS0328** HC-SR04 Ultrasonic Sensor
- **KS0459** RGB LED Module
- **KS0019** Passive Buzzer Alarm Module
- **KS0001** UNO R3 Board

-----

## License

MIT — free to use, modify, and share.