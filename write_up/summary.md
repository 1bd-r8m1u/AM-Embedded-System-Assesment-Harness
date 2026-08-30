# THE WRITE UP

The ECU evaluates the available system inputs and defaults to a safe SYSTEM_OFF state. The system is only enabled when no safety fault is detected. I treated communication status and data freshness as important for networked components, since valid communication does not necessarily mean that the latest measurement has been received.

The system switches OFF for the following conditions:

- BMS: communication loss, stale data, or any cell voltage outside 3000–4200 mV.
- Battery temperature: temperature above 80 °C, or an invalid temperature reading.
- Inverter: communication loss, stale data, the inverter not running, or a non-zero fault code.
- Relay/contactor: commanded and reported positions do not match. This covers both stuck-open and stuck-closed conditions.
- Grid: grid absence, voltage outside the selected operating range, or frequency outside 49–51 Hz.

The freshness check uses the simulated system time and compares it with each component's last_update_ms. A reading is considered stale when its age exceeds 5000 ms. This avoids relying on a fixed timestamp value and instead measures how old the data actually is.

The door/tamper switch is handled differently. A door trigger alone does not shut the system down because it is primarily a security/tamper event rather than evidence of an electrical fault. It activates both the buzzer and notification flag. If a door event occurs alongside a safety fault, the safety fault still causes the system to switch OFF.

Notifications are used to inform the user of conditions requiring attention, while the buzzer is reserved for conditions considered to require more immediate attention. Cell voltage faults and stale data therefore generate notifications without necessarily activating the buzzer, while conditions such as excessive battery temperature, inverter communication loss, relay disagreement, grid faults, and tamper events activate both.

The supplied scenarios do not provide changing PV measurements or non-zero inverter fault codes, so these cannot be validated through scenario testing. The inverter fault-code check was nevertheless retained because the field is explicitly provided by the interface.