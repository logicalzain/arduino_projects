
# Automatic Water Dispenser (Ultrasonic Sensor + Pump)

This project automatically turns a water pump ON when an object (usually a hand/cup) comes close to an ultrasonic sensor. It turns the pump OFF when the object moves away. It’s a simple, practical “touchless dispenser” demo.

## What You Get (Features)

- **Touchless detection** using an ultrasonic sensor (HC-SR04 style).
- **Automatic pump control** (ON when close, OFF when far).
- **Hysteresis band** to reduce rapid ON/OFF switching:
	- ON when distance `< 5 cm`
	- OFF when distance `>= 8 cm`
- **Serial Monitor logging** of distance readings for debugging/calibration.

## IMPORTANT Safety & Power Notes (Read This)

Do **not** power a DC water pump directly from an Arduino pin.

You typically need:

- A **MOSFET or NPN transistor driver** (logic-level MOSFET recommended)
- A **flyback diode** across the pump terminals (for DC pumps)
- An **external power supply** for the pump (matched to pump voltage/current)
- Common **GND connection** between Arduino and external supply

If you use a relay module instead, use a proper relay module with transistor + diode already included.

## Parts Required

- Arduino Uno / Nano (or similar)
- Ultrasonic sensor (e.g., **HC-SR04**)
- Small water pump (DC)
- Driver stage (MOSFET/transistor module or relay module)
- External power supply for the pump (as required by the pump)
- Breadboard/jumper wires
- Tubing + water container

## Pin Mapping (From Code)

```cpp
#define trigPin 12
#define echoPin 13
#define pumpPin 3
```

- Ultrasonic **TRIG** → D12
- Ultrasonic **ECHO** → D13
- Pump control signal → D3

The sketch also sets D4 as output:

```cpp
pinMode(4, OUTPUT);
```

But D4 is not used elsewhere (you can use it later for an LED indicator if you want).

## Wiring Guide (Typical)

### Ultrasonic Sensor (HC-SR04)

- VCC → 5V
- GND → GND
- TRIG → D12
- ECHO → D13

### Pump Driver (Example: N-channel MOSFET)

- Arduino D3 → MOSFET gate 
- Pump negative → MOSFET drain
- MOSFET source → GND
- Pump positive → external supply +V
- Flyback diode across pump terminals (stripe/cathode to +V)
- External supply GND → Arduino GND (common ground)
- A 470 microfarad, 16v capacitor across pump supply can help reduce noise.

## How It Works (High-Level)

1. Arduino triggers an ultrasonic pulse using `trigPin`.
2. It measures how long the echo takes to return using `pulseIn()` on `echoPin`.
3. It converts time to distance in cm:

$$
	ext{distance} = \frac{\text{duration} \times 0.034}{2}
$$

Where 0.034 cm/µs is the approximate speed of sound.

4. If distance is very small (hand close), pump turns ON.
5. When the hand moves away enough, pump turns OFF.

## Code Walkthrough

### Constants and globals

- `trigPin`, `echoPin`, `pumpPin`: hardware pin assignment.
- `duration`: echo pulse duration.
- `distance`: calculated distance (cm).



In the current code, these are **not used** (pump is controlled as simple ON/OFF).

### `getDistance()`

This function:

1. Sends a 10µs trigger pulse.
2. Uses `pulseIn(echoPin, HIGH)` to read echo duration.
3. Returns distance in cm.

Note: there is a `delay(100);` after the `return`. That line never runs because `return` exits the function immediately. It doesn’t break the project, but it also doesn’t add any delay.

### `setup()`

- Sets pin modes for trig/echo/pump.
- Starts Serial at 9600 for debugging.

### `loop()`

1. Reads `distance = getDistance()`.
2. Prints distance to Serial Monitor.
3. Applies control logic:

```cpp
if (distance < 5) {
	digitalWrite(pumpPin, HIGH);
}
else if (distance >= 8) {
	digitalWrite(pumpPin, LOW);
}
```

The 5–8 cm gap is hysteresis: if the hand is hovering around the threshold, the pump won’t rapidly chatter ON/OFF.

## Calibration / Tuning

### 1) ON distance

- Change `5` (cm) to your preferred activation distance.

### 2) OFF distance

- Change `8` (cm) to your preferred deactivation distance.
- Keep OFF threshold **greater** than ON threshold for hysteresis.

### 3) Mechanical placement

- Mount sensor so it “sees” the hand area clearly.
- Avoid angled surfaces that reflect sound away.
- Keep sensor away from water splashes.

## How To Run

1. Wire the ultrasonic sensor and pump driver as described.
2. Upload the sketch.
3. Open Serial Monitor at `9600` baud.
4. Bring your hand/cup near the sensor:
	 - Under ON threshold → pump turns ON.
	 - Move away beyond OFF threshold → pump turns OFF.

## Troubleshooting

### Pump never turns on

- Verify driver stage (MOSFET/transistor/relay) wiring.
- Confirm pump has correct external power.
- Check common ground between Arduino and pump supply.
- Ensure `pumpPin` actually connects to your driver input.

### Distance reads 0 or random values

- Check TRIG/ECHO wiring.
- Reduce electrical noise (pump motors generate noise).
- Consider adding filtering capacitors to pump supply and keeping sensor wires short.

### Pump flickers ON/OFF

- Increase hysteresis gap (e.g., ON < 6 cm, OFF >= 10 cm).
- Add a short software debounce / average multiple readings (future improvement).

## Limitations / Notes

- Ultrasonic readings can be affected by angle, surface material, and environmental noise.
- `pulseIn()` can block waiting for echo; in noisy environments you may want to use a timeout in `pulseIn()` as an improvement.

## Good Additions (If You Want To Extend It)

- Use D4 for an LED indicator (pump active).
- Implement PWM speed ramping for a smoother pump start (the variables are already declared).
- Add a timeout / safety limit (e.g., max pump ON time).

## Student Checklist (Report Content)

- Objective: touchless dispensing using ultrasound distance
- Hardware: sensor + driver + pump + power design
- Algorithm: distance measurement + hysteresis control
- Calibration: thresholds and placement
- Safety: why external power + flyback diode is required

