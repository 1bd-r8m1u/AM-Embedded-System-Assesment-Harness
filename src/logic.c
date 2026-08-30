// This is the only file you should edit.

#include "logic.h"
#include "mock_hw.h" // for read_system_time_ms() 

SystemOutputs evaluate_system_state(BmsData bms, BatteryTempData batt_temp,
                                    InverterData inverter, PvData pv,
                                    GridData grid, RelayState relay,
                                    DoorSwitchData door) {

    SystemOutputs out = {0}; // fail-safe by default
    bool safety_fault = false;

    // Door/tamper response
    if (door.triggered) {
        out.buzzer_on = true;
        out.notification_flag = true;
    }

    // Battery temperature
    if (!batt_temp.valid) {
        safety_fault = true;
        out.notification_flag = true;
        out.buzzer_on = true;
    } else if (batt_temp.temp_c > 80.0f) {
        safety_fault = true;
        out.notification_flag = true;
        out.buzzer_on = true;
    }

    // BMS communication
    if (bms.comms_ok == false) {
        safety_fault = true;
        out.notification_flag = true;
    }

    // BMS Freshness
    uint32_t current_time = read_system_time_ms();
    
    if (current_time - bms.last_update_ms > 5000) {
        safety_fault = true;
        out.notification_flag = true;
    }

    // BMS Voltage
    for (int i = 0; i < BMS_NUM_CELLS; i++) {
        if (bms.cell_voltages_mv[i] < 3000.0f ||
            bms.cell_voltages_mv[i] > 4200.0f) {
            safety_fault = true;
            out.notification_flag = true;
        }
    }


    // Inverter
    // TODO: comms + freshness + running + fault code
    // Inverter comms
    if( inverter.comms_ok == false) {
        safety_fault = true;
        out.notification_flag = true;
        out.buzzer_on = true;
    }
    
    // Inverter Freshness
    if (current_time - inverter.last_update_ms > 5000) {
        safety_fault = true;
        out.notification_flag = true;
    }

    //  Inverter Running
    if (inverter.running == false) {
        safety_fault = true;
        out.notification_flag = true;
    }

    // Inverter Fault Code
    if (inverter.fault_code != 0) {
        safety_fault = true;
        out.notification_flag = true;
        out.buzzer_on = true;
    }

    // Grid Presence
    if (grid.present == false) {
        safety_fault = true;
        out.notification_flag = true;
    }

    // Grid Voltage
    if (grid.voltage_v < 207.0f || grid.voltage_v > 253.0f) {
        safety_fault = true;
    }

    // Grid Frequency
    if (grid.frequency_hz < 49.0f || grid.frequency_hz > 51.0f) {
        safety_fault = true;
        out.notification_flag = true;
        out.buzzer_on = true;
    }

    // Relay
    if (relay.commanded_closed != relay.feedback_closed) {
        safety_fault = true;
        out.notification_flag = true;
        out.buzzer_on = true;
    }

    // Fail-safe: only enable the system when no safety fault is present.
    if (!safety_fault) {
        out.state = SYSTEM_ON;
    }

    return out;
}