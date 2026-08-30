## Findings from reading the fault scenarios 

### System purpose

The ECU Evaluates the inputs inorder to to choose the vialble response for the scenarios

no clue why the fault_code is always 0 in EVERYTHING; but maybe can use it as a design choice??

I need to set up some thresholds for the float values, like voltage and temp and data freshness, and im just gonna steal it from nominal and fault scenarios.

> ## Nominal:
Battery;
cell_volatage = 37000 mV
current_amps = -2.5
batt_temp = 25
update_ms = 100000 - 99950 = 50
Inverter;
update_ms = 50
Solar Panel; <DOES NOT CHANGE AT ALL>
voltage_v = 380
current_a = 8
Grid;
voltage_v = 230
frequency_hz = 50
Door;
timestamp_ms = 0
Total Sim Time (.sim.time_ms)= 100000

Ok so system will be off if these values are changed in the scenarios or if the comms arnt giving a handshake or if 

so for each:

## Decision Set

For BMS:
 If comms are lost -> Off
 If data is stale -> Off
 If battery is less than 3000mv or grater than 4200mV -> Off
 If temperature is grater than 80 degrees -> Off

For Inverter:
 If comms are lost -> Off
 If data is stale -> Off

For Relay:
 If commanded and feedback arn't equal -> Off

For Grid:
 If the Grid is absent -> Off
 If voltage is greater than 253V and less than 207V -> Off
 If frequency is less than 49Hz and grater than 51Hz -> Off

For Door:
 If the Door is triggered; send a notif and turn on buzzer

For anything else:
 System_ON

## Freshness / system time

Theres no freshness measurement in envaluate_system_state

obviously stale data should be based on the AGE of the data, and not whether the timestamp is below a fixed number, but how do i calculate that

Nominal:
- current time = 100000 ms
- last update = 99950 ms
- age = 50 ms

Stale scenarios:
- current time = 100000 ms
- last update = 20000 ms
- age = 80000 ms

Done the thresholds; its all feeling light now

PV doesn't change in any scenario, so there is no scenario-derived threshold I can justify for PV voltage/current.

Inverter fault_code is also 0 in every supplied scenario.
Could still treat non-zero as a fault because the field clearly exists, but it isn't tested by the provided scenarios.

## More findings

Current test output now matches intended decision set.

Notification vs buzzer:
- Notification = user should be informed, but not necessarily immediate physical attention.
- Buzzer = fault deserves immediate attention/check.
- OFF = system cannot safely continue operating.

Door:
- Door alone -> system remains ON, notification + buzzer.
- Door is treated as tamper/security event rather than electrical safety fault.
- Door + another safety fault -> safety fault determines OFF.

BMS:
- Lost comms -> OFF + notification.
- Stale data -> OFF + notification.
- Cell voltage outside 3000-4200 mV -> OFF + notification.
- High battery temperature -> OFF + notification + buzzer.

Inverter:
- Lost comms -> OFF + notification + buzzer.
- Stale data -> OFF + notification.
- Not running -> OFF.
- Non-zero fault code -> OFF.

Relay:
- commanded_closed != feedback_closed -> OFF + notification + buzzer.
- Stuck open and stuck closed are both covered by the same comparison.

Grid:
- absent -> OFF + notification + buzzer.
- voltage outside chosen range -> OFF.
- frequency outside 49-51 Hz -> OFF + notification + buzzer.

PV:
- Need to review separately. types.h only provides voltage/current.
- No PV comms or timestamp exists, so cannot implement freshness/comms checks from provided data.

Battery temperature sensor:
- temp_c is currently checked.
- valid field exists and needs a design decision.
- If invalid means the reading cannot be trusted, it may need to be treated as a safety fault.

Freshness:
- read_system_time_ms() gives simulated current time.
- 5000 ms is being used as the stale threshold.
- Should compare current simulated time against last_update_ms rather than hard-code sim_time_ms.

General:
- Multiple simultaneous faults naturally produce OFF.
- Outputs are accumulated independently from safety_fault.
- System defaults to OFF and is only set ON when no safety fault exists.