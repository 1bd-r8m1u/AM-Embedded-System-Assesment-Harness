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