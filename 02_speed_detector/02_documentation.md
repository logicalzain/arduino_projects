
# Speed Detector (2-Sensor + I2C LCD + Buzzer)

This project measures the speed of a moving object (toy car, hand, etc.) as it passes between two sensors placed a known distance apart. The result is shown on a 16x2 I2C LCD, and a buzzer pattern indicates **safe** vs **over-speeding**.

## What You Get (Features)

- **Speed measurement** using time-of-flight between two sensors.
- **Direction support**: works whether the object goes Sensor1 → Sensor2 or Sensor2 → Sensor1.
- **Live LCD messages**: waiting state, speed display, and timeout message.
- **Overspeed alert**: buzzer beeps fast when speed is above the set limit.
- **Timeout handling**: resets if the object stops between sensors (3 seconds).

## How It Works (High-Level)

1. The system waits until **either** sensor is triggered.
2. When the first sensor triggers, the sketch stores the start time (`time1`) and the direction.
3. It keeps checking the other sensor.
4. When the second sensor triggers, it stores the end time (`time2`), calculates elapsed time, then computes speed.
5. It displays the speed in km/h, shows Safe/Over Speeding, and beeps the buzzer for 2 seconds.

Speed calculation:

$$
v = \frac{d}{t}
$$

- `distance` is in **cm**.
- `time_taken` is in **seconds**.
- `distance / time_taken` gives **cm/s**.
- Converting cm/s → km/h: multiply by $0.036$.

## Parts Required

- Arduino Uno / Nano (or similar)
- 2x object-detection sensors (commonly IR obstacle sensors)
- 16x2 LCD with I2C backpack (address used: `0x27`)
- Active or passive buzzer
- Jumper wires, breadboard
- Optional: external 5V supply if your sensors/LCD need more stable power

## Pin Mapping (From Code)

- **Sensor 1 input**: D11 (`pinMode(11, INPUT)`)  
- **Sensor 2 input**: D13 (`pinMode(13, INPUT)`)  
- **Buzzer output**: D9 (`pinMode(9, OUTPUT)`)  

### LCD (I2C)

The code uses `LiquidCrystal_I2C lcd(0x27, 16, 2);`.

Typical Arduino Uno I2C wiring:

- LCD **SDA** → A4
- LCD **SCL** → A5
- LCD **VCC** → 5V
- LCD **GND** → GND

On some boards (Mega, Leonardo), SDA/SCL pins differ.

## Sensor Wiring Notes (Important)

The sketch assumes the sensor output becomes **LOW** when triggered:

```cpp
if (digitalRead(11) == LOW) { ... }
```

That usually happens when:

- The sensor module outputs LOW on detection, **or**
- Your sensor is wired with an internal pull-up and pulls LOW when blocked.

If your sensor outputs **HIGH** on detection, the project will never start timing. In that case, you’d need to invert the logic in code (documented in “Customization”).

## Key Parameters You Can Change

### 1) Sensor spacing (`distance`)

```cpp
float distance = 14.00; // cm
```

Set this to the **real physical distance** between your two sensors (in cm). Measure from the point where the object is detected by each sensor.

### 2) Timeout window

```cpp
else if (elapsed > 3000) { ... }
```

If you expect slower objects, increase this value (milliseconds).

### 3) Overspeed limit

```cpp
if (speed > 5) { ... }
```

Change `5` to whatever speed limit you want in km/h.

### 4) Buzzer beep pattern

```cpp
beepDelay = 200;  // fast
beepDelay = 1000; // slow
```

Smaller `beepDelay` = faster beeping.

## Code Walkthrough (What Each Part Does)

### Libraries + LCD setup

- Uses `LiquidCrystal_I2C` to control a 16x2 LCD over I2C.
- LCD is initialized in `setup()` and shows a 2-second splash screen.

### State variables in `loop()`

- `started`: becomes `true` once the first sensor is triggered.
- `waiting`: controls the “Waiting for vehicle…” message so it isn’t rewritten every loop iteration.
- `direction`: stores which sensor triggered first.

### Detection flow

1. If not started, it checks sensor pins:
	- If Sensor 1 triggers first → `direction = 1`
	- If Sensor 2 triggers first → `direction = 2`
2. If started:
	- If the other sensor triggers, call `calculate_speed()`.
	- If 3 seconds pass without the second sensor, show “Timeout! Too slow/stopped”.

### `calculate_speed()`

- Captures end time (`time2`) and computes `time_taken`.
- Computes speed and converts to km/h.
- Displays:
  - Line 1: `Speed: <value> km/h`
  - Line 2: Safe Speed / Over Speeding!
- Beeps for 2 seconds using a `while` loop.

## How To Use (Procedure)

1. Place the two sensors in a straight line, distance = value in code.
2. Power the Arduino and LCD.
3. LCD shows “Waiting for vehicle…”
4. Move the object through both sensors.
5. Read the speed on LCD; listen for buzzer alert.
6. You have to set or adjust the sensors to ensure they trigger reliably at the intended points.

## Common Problems & Fixes

### LCD shows nothing

- Check I2C address (`0x27` is common, but sometimes it is `0x3F`).
- Check wiring: SDA/SCL correct for your board.
- Adjust LCD contrast potentiometer on the I2C backpack.

### Speed always wrong

- Verify `distance` matches actual spacing (cm).
- Ensure the object triggers sensors at the intended points.
- Ensure the sensors are stable (avoid ambient light interference for IR sensors).

### Always “Timeout!”

- Second sensor is not triggering (alignment/wiring issue).
- The sensor output logic is reversed (HIGH on detect). See below.

## Customization: If Your Sensor Triggers HIGH

If your modules output HIGH on detection, change detection checks from `== LOW` to `== HIGH` in:

- First-trigger checks (start timing)
- Second-trigger checks (stop timing)

## Notes / Limitations

- This measures average speed between two points, not instantaneous speed.
- Accuracy depends on sensor response time and consistent triggering.
- D13 on Uno is shared with the onboard LED circuit; it can still be used as input, but noisy modules may behave better on another pin.

## Student Checklist (What To Mention in Your Report)

- Objective: measure speed using 2 sensors + timing
- Hardware list + wiring table
- Algorithm flow: waiting → start timing → stop timing → compute → alert
- Calibration: sensor spacing and speed limit
- Results: example measurements + discussion on error sources

