# Digital Guitar Pedal — Embedded Systems Project (2025-2026)

This repository contains the *Digital Guitar Pedal* project created as a semester project during the 2025-2026 academic year at the Faculty of Mathematics and Informatics, University of Bucharest, Computer Science and Information Technology specialization. Code, implementation, explanations, and extra resources (pictures, schematics, documentation) are all included.

## Author

- **Preoteasa Mihai-Alexandru** — Computer Science and Information Technology, University of Bucharest

## Coordinator

- **PhD Student Andrei Dumitriu**

## Project Overview

The Digital Guitar Pedal is a real-time audio effects processor built on Arduino Uno, transforming the signal of an electric guitar through three classic rock effects: **Clean Boost**, **Overdrive**, and **Fuzz**. The pedal sits between the guitar and an external amplifier, modifying the audio signal in real time. Unlike analog pedals where each effect requires a dedicated circuit, this digital implementation runs all effects in software on the same hardware — switching between them requires only a few lines of code. The project was developed over three hardware iterations, each teaching valuable lessons about audio circuit design, noise mitigation, and real-time embedded programming. The architecture is inspired by the open-source [pedalSHIELD UNO](https://www.electrosmash.com/pedalshield-uno) by ElectroSmash, with several custom adaptations including an I²C LCD interface and a simplified output filter.

<img width="1200" height="1600" alt="pedala_lcd_bypass" src="https://github.com/user-attachments/assets/16221fd2-8ee3-4df0-80c1-6f78911670e4" />


<details>
<summary><h1>Digital Guitar Pedal Project</h1></summary>

This is a real-time multi-effects guitar pedal implementation built on Arduino Uno. The project combines an LM358P operational amplifier as input buffer, PWM audio output with RC low-pass filtering, an I²C LCD display, and a complete user interface with foot-switch, navigation buttons, gain potentiometer, and status LED.

<details>
<summary><h3>Project Evolution</h3></summary>

The development of this project followed a structured path, evolving from basic signal processing tests on a breadboard to a fully functional pedal connected to a professional amplifier:

### 1. Iteration I — Breadboard Prototype with LM386

Initially, we focused on validating the core concept: getting an Arduino to process an audio signal in real time. We built the first prototype on a breadboard and used an LM386 power amplifier to drive a small speaker directly, avoiding the need for an external amplifier during early testing.

**Key Features Implemented:**

- Basic ADC input from guitar via LM358P buffer
- PWM audio output through pin D9
- First-pass Clean Boost effect for code validation
- Simple LED indicator
- Audio output through small speaker via LM386

**Technical Challenges Solved:**

- Configuring ADC registers for fast sampling (~60 kHz)
- Setting Timer 1 prescaler for 31 kHz PWM (above human hearing range)
- Creating virtual ground reference (2.5V) for bipolar signal handling
- Basic signal centering and amplitude scaling

**Outcome:** The code logic worked and audio was audible, but the sound quality was unacceptable. Long breadboard wires acted as antennas picking up electromagnetic interference, and mechanical contacts caused intermittent signal dropouts. Touching any wire dramatically changed the signal. It was clear that a soldered board was required.

### 2. Iteration II — Soldered Perfboard with LM386 (Failed)

Once the breadboard prototype validated the concept, we migrated all components to a perfboard and soldered every connection. We expected this to solve the noise problems.

**Major Changes:**

- All components soldered onto perfboard for stable connections
- Compact layout with shorter wires
- Same LM386 + speaker output topology
- Added basic RC filter on PWM output

**Outcome:** The result was worse, not better. The LM386 completely overwhelmed the audio signal with an infernal hum. Despite stable contacts, the noise was unbearable.

**Root Cause Analysis:**

- The LM386 power amplifier drew large currents through the same ground plane as the small-signal circuits (guitar signal, LM358P buffer, Arduino)
- These large currents created voltage fluctuations on the ground rail (**ground loop**)
- The millivolt-level guitar signal references this ground, so the fluctuations appeared directly as noise in the audio
- Conclusion: power amplification and small-signal processing cannot coexist on the same small board

**Lesson Learned:** Audio circuit design fundamentally separates small-signal stages from power stages — typically via star grounding, separate ground planes, or physical separation. The cleanest solution was to remove the LM386 entirely.

### 3. Iteration III — External Amplifier + Complete Interface (Functional)

The final implementation transformed the project into a fully functional pedal by externalizing the power amplification and adding a complete user interface.

**Major Changes:**

- LM386 removed entirely from the pedal
- Output routed via 6.35mm jack to external Marshall Code 25 guitar amplifier
- Power switched from USB to 9V battery (eliminated laptop-injected noise)
- Added decoupling capacitors (4.7µF) near LM358P and on virtual ground node
- Complete user interface added: I²C LCD, foot-switch, two navigation buttons, gain potentiometer, status LED

**Effects Implementation:**

- **Clean Boost** — linear amplification (1x to 3x) with hard limiting at output range
- **Overdrive** — two-stage soft-clipping with 4:1 compression ratio above threshold, ceiling at value 115
- **Fuzz** — aggressive hard-clipping at small threshold, producing near-square-wave distortion
- **Bypass** — unprocessed signal pass-through

**User Interface:**

- LCD displays active effect or "STATUS: BYPASS"
- Two push buttons for navigating between effects (forward/backward)
- Foot-switch toggles between effect-active and bypass modes
- Gain potentiometer adjusts effect intensity in real time
- Status LED indicates active/bypass state

**Audio Quality Improvements:**

- Digital noise gate with hysteresis (two thresholds + 100ms release time)
- Optimized RC output filter (cutoff at 15.9 kHz)
- Power supply decoupling for clean reference voltage
- Battery power eliminates USB interference

</details>

<details>
<summary><h3>Hardware Components and Pin Configuration</h3></summary>

| Component | Quantity | Purpose |
|-----------|----------|---------|
| Arduino Uno (ATmega328P) | 1 | Main microcontroller |
| LM358P Operational Amplifier | 1 | Input buffer (high-Z input) |
| 16x2 LCD Display (I²C 0x3F) | 1 | Effect status display |
| 10 kΩ Potentiometer | 1 | Gain control |
| Push Buttons | 2 | Effect navigation |
| Foot-switch | 1 | Bypass toggle |
| LED (5mm) | 1 | Status indicator |
| 6.35mm Audio Jacks | 2 | Input/Output |
| 100 kΩ Resistors | 2 | Virtual ground divider |
| 1 kΩ Resistor | 1 | RC output filter |
| 10 nF Capacitor | 1 | RC output filter |
| 4.7 µF Electrolytic Capacitors | 2 | Power supply decoupling |
| 9V Battery + Clip | 1 | Power source |
| Perfboard & Jumper Wires | - | Final assembly |

| Component / Function | Signal / Pin | Arduino Pin |
|----------------------|--------------|-------------|
| Guitar Signal Input (via LM358P) | ADC | A0 |
| Gain Potentiometer | ADC | A1 |
| Foot-switch | Digital (INPUT_PULLUP) | A2 |
| LCD Display (I²C - 0x3F) | SDA | A4 |
| | SCL | A5 |
| Push Button "Next" | Digital (INPUT_PULLUP) | D7 |
| PWM Audio Output | Timer 1 PWM | D9 |
| Status LED | Digital Output | D12 |
| Push Button "Previous" | Digital (INPUT_PULLUP) | D13 |
| Power Input | VIN (9V battery +) | VIN |
| Common Ground | GND | GND |

**Pin Selection Rationale:**

- **D9 for PWM output**: D9 is controlled by Timer 1, which is independent of Timer 0 (used by `millis()` and `delay()`). Modifying Timer 1's prescaler to achieve 31 kHz PWM does not interfere with Arduino's timing functions.
- **Avoiding PWM pins for buttons**: Configuring PWM-capable pins (D3, D5, D6, D10, D11) as digital inputs creates audible "pops" in the output signal due to internal timer cross-talk.
- **A2 for foot-switch**: Analog pins can be used as digital I/O, freeing up digital pins for other components.

</details>

<details>
<summary><h3>Signal Flow & Circuit Architecture</h3></summary>

## Signal Path

```
Guitar → Coupling Cap → Virtual Ground Mix → LM358P Buffer → ADC (A0)
                                                                 ↓
                                                          Arduino DSP
                                                                 ↓
External Amp ← Output Jack ← RC Low-Pass Filter ← PWM (D9)
```

## Input Stage

The guitar produces a bipolar signal (oscillating around 0V, typically ±200mV). Since Arduino's ADC only reads positive voltages (0-5V), the signal must be shifted onto a virtual ground reference:

- **Virtual ground**: Two 100kΩ resistors between +5V and GND create a 2.5V midpoint
- **Stabilization**: A 4.7µF capacitor between the virtual ground node and GND filters out fluctuations
- **Coupling**: The guitar signal is mixed onto this 2.5V pedestal, keeping the entire waveform within the 0-5V ADC range

The **LM358P operational amplifier** is configured as a unity-gain buffer (voltage follower):
- Pins 1 and 2 are tied together (output to inverting input)
- Pin 3 receives the biased guitar signal
- High input impedance prevents loading the guitar's pickups
- Low output impedance drives the ADC reliably

## Output Stage

Arduino Uno has no DAC, so audio output uses **Pulse Width Modulation (PWM)**:

- Pin D9 generates 31.25 kHz square wave pulses
- Pulse width encodes the audio sample value (0-255)
- An **RC low-pass filter** reconstructs the analog audio

The filter consists of a 1 kΩ resistor in series with a 10 nF capacitor to ground:

```
Cutoff frequency: fc = 1 / (2π × R × C) = 1 / (2π × 1000 × 10⁻⁸) ≈ 15.9 kHz
```

This cutoff is high enough to preserve all useful guitar frequencies (up to ~5 kHz for harmonics) while attenuating the 31 kHz PWM carrier significantly.

## Power Supply

- **9V battery** connects to Arduino's VIN pin
- Arduino's internal voltage regulator produces clean 5V for the circuit
- **Decoupling capacitors** (4.7µF) near LM358P and on virtual ground stabilize the supply
- Battery power eliminates noise injection from laptop USB

</details>

<details>
<summary><h3>Software Architecture</h3></summary>

## Critical Register Configuration

Two register modifications in `setup()` are essential for audio-quality processing:

```cpp
ADCSRA = (ADCSRA & 0xF8) | 0x04;        // ADC prescaler = 16 (~60 kHz sampling)
TCCR1B = (TCCR1B & 0b11111000) | 0x01;  // Timer 1 prescaler = 1 (31.25 kHz PWM)
```

- **ADC acceleration**: Default prescaler (128) gives ~9 kHz sample rate — too slow for audio. Prescaler 16 raises this to ~60 kHz.
- **PWM frequency boost**: Default ~490 Hz PWM is audible as constant whine. 31.25 kHz pushes it above human hearing range.

## Main Loop Structure

```cpp
void loop() {
    // Non-blocking interface poll (every 30ms)
    if (millis() - lastReadTime > 30) {
        lastReadTime = millis();
        readButtons();
        gainCache = analogRead(potGain);
    }
    
    // Audio processing (runs at full speed)
    int rawSignal = analogRead(guitarPin);
    int centered = rawSignal - 512;  // remove virtual ground offset
    
    int output;
    if (isBypass) {
        output = rawSignal >> 2;
    } else {
        output = processEffect(centered);
    }
    
    analogWrite(outputPin, output);
}
```

User interface polling is decoupled from audio processing using `millis()`-based timing. Between button reads, the main loop processes dozens of audio samples, ensuring real-time audio while keeping UI responsive.

## Effect Algorithms

```cpp
// CLEAN BOOST — linear amplification, no waveform distortion
int gain = map(gainCache, 0, 1023, 1, 3);
long output = (long)centered * gain;
output = constrain(output, -127, 127);

// OVERDRIVE — two-stage soft-clipping
int gain = map(gainCache, 0, 1023, 4, 12);
long amplified = (long)centered * gain;
if (amplified > 80) {
    output = 80 + ((amplified - 80) >> 2);  // 4:1 compression
    if (output > 115) output = 115;
}

// FUZZ — aggressive hard-clipping
int gain = map(gainCache, 0, 1023, 20, 80);
long amplified = (long)centered * gain;
if (amplified > 20) output = 110;
else if (amplified < -20) output = -110;
else output = amplified * 5;
```

## Noise Gate with Hysteresis

```cpp
int amplitude = abs(centered);
if (amplitude > 12) {
    gateOpen = true;
    lastSignalTime = millis();
} else if (amplitude < 4 && (millis() - lastSignalTime > 100)) {
    gateOpen = false;
}
```

The gate uses two thresholds (open at 12, close at 4) plus a 100ms release time, preventing the gate from chopping off the natural decay of sustained notes.

</details>

<details>
<summary><h3>Effects & Audio Processing</h3></summary>

### Clean Boost
- **Type**: Linear amplification, no waveform alteration
- **Gain range**: 1x to 3x (controlled by potentiometer)
- **Clipping**: Hard limiting at output range only
- **Use case**: Solo highlighting, pushing tube amplifiers into natural saturation
- **Character**: Pure, transparent — guitar sounds the same, just louder

### Overdrive (Soft-Clipping)
- **Type**: Two-stage soft-clipping
- **Gain range**: 4x to 12x
- **Algorithm**: Above threshold (80), values are compressed with 4:1 ratio via bit-shift (>> 2), then ceiling at 115
- **Use case**: Blues, classic rock, warm crunch tones
- **Character**: Warm, creamy — simulates tube amp warmth, preserves note clarity

### Fuzz (Hard-Clipping)
- **Type**: Aggressive hard-clipping with massive gain
- **Gain range**: 20x to 80x
- **Algorithm**: Anything above small threshold (20) is instantly clamped to maximum value (110)
- **Use case**: Garage rock, psychedelic rock (think Hendrix's "Purple Haze")
- **Character**: Dirty, sustained, near-square-wave — most extreme effect

### Bypass
- Foot-switch toggles between effect-active and bypass modes
- In bypass, signal passes through unmodified (only signal level scaling for PWM output)
- LCD displays "STATUS: BYPASS" / "Sunet Curat amp"
- LED stays off during bypass, on during effect-active

</details>

<details>
<summary><h3>Noise Mitigation Strategies</h3></summary>

Noise was the project's biggest challenge. The final solution attacks noise sources from four angles:

### 1. Physical Construction
- **Migration from breadboard to soldered perfboard** eliminated antenna-like long wires and unstable mechanical contacts
- Compact component placement minimizes wire length
- Signal ground and power ground kept separate where possible

### 2. Power Supply Cleanup
- **9V battery replaces USB power** — eliminates laptop-injected switching noise
- **Internal regulator** on Arduino produces clean 5V from battery
- **Decoupling capacitors (4.7µF)** placed at two critical points:
  - Between LM358P VCC (pin 8) and GND (pin 4)
  - Between virtual ground node and GND
- These capacitors act as local energy reservoirs, absorbing rapid voltage spikes and supplying instantaneous current demands

### 3. Reference Voltage Stabilization
- Virtual ground divider (2× 100kΩ) provides 2.5V midpoint
- Bypass capacitor on virtual ground filters fluctuations
- Initial issue (node at 3.5-4V) was solved by adding isolating resistor between node and LM358P input

### 4. Digital Filtering
- **Noise gate** with hysteresis cuts background hiss when not playing
- Two-threshold design (open at 12, close at 4) prevents gate chatter
- 100ms release time allows natural note decay before muting

### Known Residual Noise Sources
- Unshielded cables between board and foot-switch
- Non-metallic enclosure (no EM shielding)
- Unshielded guitar internal cavity (Epiphone Les Paul) — would benefit from aluminum foil Faraday cage

</details>

<details>
<summary><h3>Known Limitations</h3></summary>

This is a prototype project, and several limitations are acknowledged:

### Hardware Limitations
- **8-bit audio resolution** — Limited by Arduino's PWM. Commercial pedals use 24-bit.
- **No memory-based effects** — Arduino Uno's 2KB RAM cannot store the audio buffers required for Delay or Reverb effects (200ms at audio rate ≈ 12KB).
- **Sample rate variations** — Audio processing rate depends on the active effect's computation complexity, introducing minor jitter.
- **Non-metallic enclosure** — The pedal case does not provide EM shielding. A professional version would use a grounded aluminum enclosure.

### Implementation Limitations
- **Guitar shielding not implemented** — The Epiphone Les Paul used for testing has unshielded internal cavities. Adding aluminum foil shielding (Faraday cage) would further reduce hum, especially with high-gain effects.
- **Unshielded internal cables** — Cables between the board and foot-switch could pick up interference; shielded cables would help.
- **No oscilloscope-based noise measurement** — Validation relied on listening tests and Serial Plotter visualization rather than calibrated SNR measurements.

### Software Limitations
- **No interrupt-driven audio** — Polling-based approach is simpler to debug but limits maximum achievable sample rate.
- **No persistent settings** — Effect selection and gain preferences reset on power cycle (no EEPROM storage).

</details>

<details>
<summary><h3>Future Work — Bachelor's Thesis Direction</h3></summary>

The natural evolution of this project — planned as the topic of the **bachelor's thesis** — is an **AI-powered intelligent pedal** running on a more capable platform.

### Hardware Migration
- **Platform**: Raspberry Pi 4/5 or NVIDIA Jetson Nano/Orin
- **Audio I/O**: Professional codecs (PCM1808 ADC, PCM5102 DAC) for 24-bit/96kHz quality
- **Enclosure**: Metal shielded case with touchscreen interface
- **Power**: Linear regulated PSU or battery with proper EMI filtering

### AI Features

**1. Offline Mode — "Learn from this song"**
- User provides a music track (file or YouTube URL)
- **Demucs** (developed by Meta AI) isolates the guitar stem from the full mix
- A **CNN classifier** trained on mel-spectrograms identifies which effects were used (overdrive, distortion, fuzz, wah, chorus, delay, reverb)
- A **regression network** estimates effect parameters (gain, tone, mix levels)
- Result: A preset is saved to the pedal's library

**2. Real-time Mode — "Match my tone"**
- The pedal continuously listens to playing
- Suggests the closest matching preset from its library
- Target latency: **<10ms** (imperceptible to the guitarist)

### Training Data Strategy

The classifier dataset will be **synthetically generated** using Spotify's [pedalboard](https://github.com/spotify/pedalboard) library to programmatically apply effects with controlled parameters to clean guitar recordings from public datasets like **GuitarSet** and **MedleyDB**. This provides thousands of labeled examples with precise ground-truth effect parameters.

### Research Contribution

While commercial software (Neural DSP) performs amplifier modeling, no commercial pedal currently offers automatic effect extraction from a song end-to-end in a physical device. This combination of source separation and effect recognition could form the basis of a paper at conferences like **DAFx** (Digital Audio Effects) or **ISMIR** (Music Information Retrieval).

</details>

<details>
<summary><h3>Media</h3></summary>

### Pin Configuration Diagram

The diagram below shows the complete pin layout, adapted from the pedalSHIELD UNO architecture with custom modifications.

### Iteration II — Failed Soldered PCB

Picture of the perfboard with integrated LM386 amplifier. Despite stable contacts, the ground loop created by the power amplifier overwhelmed the small guitar signal.

### Iteration III — Final Functional Pedal

Pictures of the finalized pedal enclosed in a 3D-printed case, showing:
- LCD display with active effect ("EFECT ACTIVAT: Clean Boost")
- Green status LED indicating effect-active mode
- Gain potentiometer
- Foot-switch
- Navigation buttons
- 9V battery connection

### Documentation

The complete project documentation (LaTeX source + PDF) is available in the repository, including:
- Detailed schematic explanations
- Iteration-by-iteration development log
- Complete code analysis
- Bibliography and references

</details>

</details>

<details>
<summary><h1>How to Use</h1></summary>

## Required Equipment

- Electric guitar with 6.35mm output jack
- Guitar amplifier with 6.35mm input
- Two 6.35mm (1/4") instrument cables
- 9V battery (or 9V DC adapter compatible with Arduino's VIN)

## Connections

1. Connect guitar to the pedal's **INPUT** jack (A0 side)
2. Connect pedal's **OUTPUT** jack (D9 side) to amplifier's input
3. Connect 9V battery to the **VIN/GND** pins on Arduino
4. Power on the amplifier (start with volume at minimum)

## Operating the Pedal

### Boot Sequence
- LCD displays splash screen briefly
- After initialization, LCD shows "STATUS: BYPASS" / "Sunet Curat amp"
- LED is **off** (bypass mode)

### Activating Effects
- Press the **foot-switch** to toggle between bypass and effect-active modes
- When effect is active:
  - LED turns **on** (green)
  - LCD shows "EFECT ACTIVAT:" with effect name

### Navigating Effects
- Press the **"Next" button** (right) to cycle: Clean Boost → Overdrive → Garage Fuzz → Clean Boost...
- Press the **"Previous" button** (left) to cycle in reverse direction
- LCD updates immediately to show the selected effect

### Adjusting Intensity
- Turn the **gain potentiometer** to adjust effect intensity in real time
- Effective gain range varies per effect:
  - Clean Boost: 1x to 3x
  - Overdrive: 4x to 12x
  - Fuzz: 20x to 80x

## Recommended Settings

| Effect | Amplifier Setting | Gain Knob | Use Case |
|--------|-------------------|-----------|----------|
| Bypass | Any | N/A | Reference clean tone |
| Clean Boost | Clean channel, moderate volume | 12-3 o'clock | Solo boost |
| Overdrive | Clean channel, higher volume | 9-12 o'clock | Blues, rock rhythm |
| Fuzz | Clean channel, moderate volume | 9 o'clock max | Lead, psychedelic |

**Tip**: For best results, start with the amplifier on a clean channel and let the pedal provide the distortion. Stacking the pedal's distortion with the amplifier's overdrive channel may cause excessive noise.

## Troubleshooting

### No Sound
- Check all cable connections
- Verify the 9V battery is charged (check Arduino's power LED)
- Ensure amplifier volume is up and on the correct input channel
- Confirm the LCD is on (indicates Arduino is powered)

### Excessive Noise / Hum
- Try alternative power source (different 9V battery)
- Move away from fluorescent lights, computer screens, WiFi routers
- Check guitar cable for damage
- Touch a metal grounded surface (your body grounding can reduce hum)

### LCD Not Displaying
- Check I²C address (default `0x3F`, sometimes `0x27`)
- Verify A4 (SDA) and A5 (SCL) connections
- Ensure backlight is enabled in code (`lcd.backlight()` in setup)

### Effect Sounds Distorted / Crackling
- Reduce gain potentiometer (signal may be clipping internally)
- Check input level — pickups with high output may overload the ADC
- Verify decoupling capacitors are properly installed near LM358P

</details>