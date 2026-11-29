# VMC Cutoff

An ESP32-based controller that cycles a home ventilation unit (VMC) on and off through a relay, based on temperature conditions.

## Idea

A VMC (Mechanical Ventilation with Heat Recovery, or simple extraction unit) keeps air renewed in a house, but it also removes warm indoor air. In winter, running it continuously causes significant heat loss and higher heating costs.

This project uses an **ESP32** microcontroller connected to:

- a **temperature sensor**, to read the current conditions;
- a **relay**, wired in series with the VMC's power supply, to switch it on or off.

The ESP32 applies user-defined rules to the temperature readings and decides when the relay should be closed (VMC running) or opened (VMC stopped).

The goal is to:

- **reduce heat loss** in winter by limiting the time the VMC runs when it is cold outside or when the indoor temperature is already low;
- **keep ventilation active** in partial cycles, so the air is still renewed regularly and humidity or pollutants do not build up.

## How it works

1. The ESP32 periodically reads the temperature from the sensor.
2. It compares the reading against configurable parameters (thresholds, durations, cycle ratios).
3. Based on these conditions, it activates or deactivates the relay.
4. The VMC thus runs in controlled cycles (for example, a few minutes of activity per hour) instead of continuously.
5. When winter conditions do not apply, the ESP32 enters **deep sleep** for the configured duration, then wakes up and reads the temperature again.
6. During each phase, the ESP32 holds the relay in its required state with the RTC GPIO hold while it sleeps: closed while the VMC runs, open during the pause, closed outside winter.

### Diagram

```mermaid
flowchart LR
    S["Temperature sensor"] -->|"readings"| E["ESP32 control logic"]
    C["User parameters"] -->|"settings"| E
    E -->|"GPIO signal"| R["Relay"]
    R -->|"switches power"| V["VMC unit"]
    V -->|"extracted warm air"| H["Heat loss limited"]
```

```mermaid
flowchart TD
    A["Read temperature"] --> B{"Below winter threshold?"}
    B -->|"Yes"| C["Relay closed, VMC on"]
    C --> C2["Deep sleep, run duration"]
    C2 --> D["Relay open, VMC off"]
    D --> D2["Deep sleep, pause duration"]
    D2 --> A
    B -->|"No"| E["Relay closed, VMC on"]
    E --> G["Deep sleep, configured duration"]
    G --> A
```

## Sleep mode

The ESP32 uses **deep sleep** in every phase, with the relay held in a known state through the RTC GPIO hold:

- **Winter, VMC running**: the relay is closed. The ESP32 sleeps for the run duration, then wakes up to open the relay.
- **Winter, pause**: the relay is open. The ESP32 sleeps for the pause duration, then wakes up to start the next cycle.
- **Outside winter**: the relay stays closed so the VMC keeps running. The ESP32 sleeps for the configured duration, wakes up, reads the temperature again, and decides whether winter conditions have returned.

The hold must be set before each `esp_deep_sleep_start()` and released after wake-up. The wiring (normally open or normally closed contact) must ensure that a power loss or reset leaves the VMC in the state you prefer, since the hold does not survive a reset.

## Configuration

The behaviour is driven by parameters that can be adjusted to fit the house and climate, such as:

- temperature thresholds that trigger activation or deactivation;
- minimum run time and pause time for each cycle;
- the activity ratio to maintain when conditions are unfavourable;
- the deep sleep duration to apply when the temperature is not in winter conditions.

## Hardware

- ESP32 board
- Temperature sensor (e.g. DHT22, DS18B20, BME280 or similar)
- Relay module rated for AC mains switching: 230 V AC, 50 Hz, with a contact rating well above the VMC load (240 VA is about 1 A at 230 V, so a 10 A contact gives a comfortable margin). Opto-isolated module with a 3.3 V or 5 V coil, driven from an ESP32 GPIO through a driver transistor if the module does not include one
- Power supply suitable for the ESP32 and the relay

> **Warning:** The VMC is connected to mains voltage. Any wiring must be done by a qualified person, with the power switched off, and in compliance with local electrical regulations.

## License

See [LICENSE](./LICENSE).
