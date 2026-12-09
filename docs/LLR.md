# MSH Low-Level Requirements (LLR)

Numbering: LLR-<MODULE>-<no>. COM = common, DEV = devices, CORE = core, UI = ui.
Status: CORE is implemented and tested. DEV and UI are drafts; their developers review them.

## common (Logger)

| ID | Requirement | REQ | Test |
|---|---|---|---|
| LLR-COM-01 | The MSH shall create the log file when it starts. | REQ4 | - |
| LLR-COM-02 | The MSH shall write one log entry for every menu operation. | REQ4 | - |
| LLR-COM-03 | The MSH shall close the log file when it shuts down. | REQ4 | - |

## devices (draft, dev1 reviews)

| ID | Requirement | REQ | Test |
|---|---|---|---|
| LLR-DEV-01 | The MSH shall derive every device from the Device base class and refer to concrete devices through Device pointers. | REQ5 | - |
| LLR-DEV-02 | The MSH shall provide at least two concrete classes for each device kind (e.g. Samsung TV and LG TV). | REQ5 | - |
| LLR-DEV-03 | The MSH shall create the smoke detector and the gas detector together as one product family. | REQ5 | - |
| LLR-DEV-04 | Each device shall have a name made of brand and model, and a data field that shows its output or state. | REQ5 | - |
| LLR-DEV-05 | The MSH shall have exactly one alarm instance, which cannot be replaced. | REQ5 | - |
| LLR-DEV-06 | Each device shall keep a power state with the values on and off. | REQ6 | - |
| LLR-DEV-07 | The MSH shall refuse to power off the smoke detector, the gas detector and the alarm. | REQ6 | - |
| LLR-DEV-08 | The MSH shall refuse to power on a device whose operation mode is inactive. | REQ6 | - |
| LLR-DEV-09 | Each device shall support changing its operation mode between active and inactive. | REQ9 | - |
| LLR-DEV-10 | WHEN a device becomes inactive, it shall notify its observers exactly once. | REQ9 | core: testFailureObserver |
| LLR-DEV-11 | WHEN more than one device of the same type is added, the MSH shall copy the configuration of the first one to the next ones. | REQ10 | - |
| LLR-DEV-12 | The configuration shall include color and illumination for a light, and resolution and FPS for a camera. | REQ10 | - |
| LLR-DEV-13 | WHEN the camera detects motion while the security system is active, the MSH shall activate the alarm, turn the lights on and call the police, in this order. | REQ13 | - |
| LLR-DEV-14 | Each step of the security sequence shall last a few seconds before the next step starts. | REQ13 | - |
| LLR-DEV-15 | WHEN the smoke or gas detector detects something, the MSH shall activate the alarm. | REQ14 | - |
| LLR-DEV-16 | The user shall be able to interrupt the detection sequence, and the MSH shall then skip the remaining steps. | REQ14 | - |
| LLR-DEV-17 | WHILE the alarm is not closed by the user, the MSH shall turn the lights on and off with a 1 second interval. | REQ15 | - |
| LLR-DEV-18 | WHEN the user does not acknowledge the lighting, the MSH shall call the fire station. | REQ16 | - |

## core (implemented, dev2)

| ID | Requirement | REQ | Test |
|---|---|---|---|
| LLR-CORE-01 | The MSH shall start in Normal mode and Normal state. | REQ7, REQ11 | testStartsInNormal |
| LLR-CORE-02 | The MSH shall create the sound system at startup. | REQ5, REQ6 | - |
| LLR-CORE-03 | The MSH shall assign device ids per device type, starting from 1. | REQ8 | testIdsArePerType |
| LLR-CORE-04 | The MSH shall not reuse the id of a removed device. | REQ8 | testRemovedIdsAreNotReused |
| LLR-CORE-05 | WHEN the user removes or powers a device that does not exist, the MSH shall report that it was not found. | REQ6, REQ8 | testRemoveAndFindMissing |
| LLR-CORE-06 | The MSH shall report the power on/off result as done, not found, critical or inactive. | REQ6 | testPowerResults |
| LLR-CORE-07 | In Normal mode the MSH shall turn the lights on, the TV off and the music off. | REQ7 | testNormalMode |
| LLR-CORE-08 | In Evening mode the MSH shall turn the lights off, the TV off and the music off. | REQ7 | testEveningMode |
| LLR-CORE-09 | In Party mode the MSH shall turn the lights on, the TV off and the music on. | REQ7 | testPartyMode |
| LLR-CORE-10 | In Cinema mode the MSH shall turn the lights off, the TV on and the music off. | REQ7 | testCinemaMode |
| LLR-CORE-11 | The MSH shall keep the camera and the detectors on in all modes. | REQ7 | testSwitchingModes |
| LLR-CORE-12 | The MSH shall keep an inactive device powered off when a mode is applied. | REQ7 | testInactiveDeviceStaysOff |
| LLR-CORE-13 | WHEN a new device is added, the MSH shall apply the current mode to it. | REQ7, REQ8 | testAddDeviceAppliesMode |
| LLR-CORE-14 | The MSH shall use the log message as the default failure notification type. | REQ9 | testDefaultIsLog |
| LLR-CORE-15 | WHEN a device fails, the MSH shall print a message for the selected notification type (log, alarm or SMS). | REQ9 | testScenarioStep27Sms, testAlarmNotification |
| LLR-CORE-16 | WHEN the user changes the notification type, the MSH shall keep watching all devices. | REQ9 | testSwitchTypeKeepsObservers |
| LLR-CORE-17 | The MSH shall provide the states Normal, High Performance, Low Power and Sleep. | REQ11 | testInitialState |
| LLR-CORE-18 | WHEN the state changes, the MSH shall store the previous state in the state list. | REQ11 | testScenarioSteps21to23 |
| LLR-CORE-19 | WHEN the user selects the previous or next state, the MSH shall restore that state from the state list. | REQ12 | testScenarioSteps21to23, testNextState |
| LLR-CORE-20 | WHEN a new state is selected after going back, the MSH shall discard the forward states. | REQ11, REQ12 | testNewStateClearsForward |
| LLR-CORE-21 | WHEN the user selects the current state again, the MSH shall not add a new entry to the state list. | REQ11 | testSameStateIgnored |

## ui (draft, dev3 reviews)

| ID | Requirement | REQ | Test |
|---|---|---|---|
| LLR-UI-01 | The MSH shall display the main menu with items [1] to [10] at startup. | REQ1 | - |
| LLR-UI-02 | The MSH shall display the main menu again after every operation. | REQ1 | - |
| LLR-UI-03 | The MSH shall select menu items with a number key and device types with a letter key (L, D, C, T, S). | REQ3 | - |
| LLR-UI-04 | WHEN the user adds devices, the MSH shall ask for the number of devices before the device type. | REQ3, REQ8 | - |
| LLR-UI-05 | WHEN the user presses 8, the MSH shall display the manual and then the menu. | REQ2 | - |
| LLR-UI-06 | WHEN the user presses 9, the MSH shall display product and developer information. | REQ1 | - |
| LLR-UI-07 | WHEN the user presses an invalid key, the MSH shall print an error message and display the menu again. | REQ3 | - |
| LLR-UI-08 | WHEN the user presses 10, the MSH shall shut down and close the log file. | REQ1, REQ4 | - |
| LLR-UI-09 | WHEN the mode changes, the MSH shall display the selected mode. | REQ7 | - |
| LLR-UI-10 | WHEN the user presses 1, the MSH shall display the state, the mode and the information of every device. | REQ1 | - |
| LLR-UI-11 | The MSH shall let the user select the failure notification type. | REQ9 | - |

## Trace: REQ -> LLR

| REQ | LLRs |
|---|---|
| REQ1 | UI-01, UI-02, UI-06, UI-08, UI-10 |
| REQ2 | UI-05 |
| REQ3 | UI-03, UI-04, UI-07 |
| REQ4 | COM-01, COM-02, COM-03, UI-08 |
| REQ5 | DEV-01..05, CORE-02 |
| REQ6 | DEV-06, DEV-07, DEV-08, CORE-02, CORE-05, CORE-06 |
| REQ7 | CORE-01, CORE-07..13, UI-09 |
| REQ8 | CORE-03, CORE-04, CORE-05, CORE-13, UI-04 |
| REQ9 | DEV-09, DEV-10, CORE-14, CORE-15, CORE-16, UI-11 |
| REQ10 | DEV-11, DEV-12 |
| REQ11 | CORE-01, CORE-17, CORE-18, CORE-20, CORE-21 |
| REQ12 | CORE-19, CORE-20 |
| REQ13 | DEV-13, DEV-14 |
| REQ14 | DEV-15, DEV-16 |
| REQ15 | DEV-17 |
| REQ16 | DEV-18 |
