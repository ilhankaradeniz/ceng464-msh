# MSH Low-Level Requirements (LLR)

Numbering: LLR-<MODULE>-<no>. COM = common, DEV = devices, CORE = core, UI = ui.
An id is never reused: a requirement that moves to another module keeps a note in "Moved requirements".
Status: CORE and DEV are implemented and tested. UI: emergency flows are implemented and tested, the menu is in progress.
"Scenario" lists the steps of The Scenario.pdf in which the requirement is visible.

## common (Logger), owner: integrator

| ID | Requirement | REQ | Test | Scenario |
|---|---|---|---|---|
| LLR-COM-01 | The MSH shall create the log file when it starts. | REQ4 | common_test: testOpenCreatesFile | 1 |
| LLR-COM-02 | The MSH shall write one log entry for every menu operation. | REQ4 | common_test: testLogWritesLines | - |
| LLR-COM-03 | The MSH shall close the log file when it shuts down. | REQ4 | common_test: testCloseStopsLogging | - |

## devices (implemented, dev1)

| ID | Requirement | REQ | Test | Scenario |
|---|---|---|---|---|
| LLR-DEV-01 | The MSH shall derive every device from the Device base class and refer to concrete devices through Device pointers. | REQ5 | devices_test | - |
| LLR-DEV-02 | The MSH shall provide a base class for lights, cameras, TVs and detectors, each with at least two concrete derived classes (Light: PhilipsLight, OsramLight; Camera: HikvisionCamera, XiaomiCamera; TV: SamsungTV, LGTV; Detector: SmokeDetector, GasDetector). | REQ5 | devices_test: Light/Camera markalari, TV, Detector | 9, 14 |
| LLR-DEV-03 | The MSH shall create the smoke detector and the gas detector together as one product family and add them to the system as one Smoke and Gas Detector device. | REQ5 | devices_test: SmokeGasDetector | 10 |
| LLR-DEV-04 | Each device shall have a name made of brand and model (e.g. "Philips Hue White A60"), a label entered by the user or set to a default value (e.g. "Chandelier", "S&G Detector"), and data fields that show its power state, its operation state and its configuration. | REQ5 | devices_test | 4, 12 |
| LLR-DEV-05 | The MSH shall have exactly one alarm instance, which cannot be replaced. | REQ5 | devices_test: Alarm | 25, 26 |
| LLR-DEV-06 | Each device shall keep a power state with the values on and off. | REQ6 | devices_test | 12 |
| LLR-DEV-07 | The MSH shall refuse to power off the smoke and gas detector and the alarm. | REQ6 | devices_test: Detector | - |
| LLR-DEV-08 | The MSH shall refuse to power on a device whose operation mode is inactive. | REQ6 | devices_test: Ariza bildirimi | - |
| LLR-DEV-09 | Each device shall support changing its operation mode between active and inactive. | REQ9 | devices_test: Ariza bildirimi | 27 |
| LLR-DEV-10 | WHEN a device becomes inactive, it shall notify its observers exactly once. | REQ9 | core_test: testFailureObserver | 27 |
| LLR-DEV-12 | The configuration shall include color and illumination for a light, and motion detection, FPS and night vision for a camera. | REQ10 | devices_test: Light, Camera | 5, 7 |
| LLR-DEV-19 | The MSH shall connect a light with a different connector (China light) through an adapter, so that it is used like any other light. | REQ5, REQ8 | devices_test: ChinaLightAdapter | 30 |
| LLR-DEV-20 | The MSH shall allow an inactive device to be powered off. | REQ6 | devices_test: Ariza bildirimi | 28 |
| LLR-DEV-21 | WHEN a camera detects motion, or the smoke and gas detector detects smoke or gas, the device shall notify its sensor listeners with the event type. | REQ13, REQ14 | devices_test: Hareket algilama, Duman/gaz algilama | 25, 26 |
| LLR-DEV-22 | A camera shall not detect motion while it is inactive, powered off or its motion detection is off; a detector shall not detect while it is inactive. | REQ13, REQ14 | devices_test: Hareket algilama, Duman/gaz algilama | - |

## core (implemented, dev2)

| ID | Requirement | REQ | Test | Scenario |
|---|---|---|---|---|
| LLR-CORE-01 | The MSH shall start in Normal mode and Normal state. | REQ7, REQ11 | testStartsInNormal | 4 |
| LLR-CORE-02 | The MSH shall create the sound system (Music System) at startup. | REQ5, REQ6 | - | 4 |
| LLR-CORE-03 | The MSH shall assign device ids per device type, starting from 1. | REQ8 | testIdsArePerType | 6, 8 |
| LLR-CORE-04 | The MSH shall not reuse the id of a removed device. | REQ8 | testRemovedIdsAreNotReused | 30 |
| LLR-CORE-05 | WHEN the user removes, powers on or powers off a device that does not exist, the MSH shall report that it was not found. | REQ6, REQ8 | testRemoveAndFindMissing | - |
| LLR-CORE-06 | The MSH shall report the power on/off result as done, not found, critical or inactive. | REQ6 | testPowerResults | 28, 31 |
| LLR-CORE-07 | In Normal mode the MSH shall turn the lights on, the TV off and the music off. | REQ7 | testNormalMode | 12, 16 |
| LLR-CORE-08 | In Evening mode the MSH shall turn the lights off, the TV off and the music off. | REQ7 | testEveningMode | 19, 20 |
| LLR-CORE-09 | In Party mode the MSH shall turn the lights on, the TV off and the music on. | REQ7 | testPartyMode | 17, 18 |
| LLR-CORE-10 | In Cinema mode the MSH shall turn the lights off, the TV on and the music off. | REQ7 | testCinemaMode | - |
| LLR-CORE-11 | The MSH shall keep the camera and the detectors on in all modes. | REQ7 | testSwitchingModes (to be confirmed) | 17-20 |
| LLR-CORE-12 | The MSH shall keep an inactive device powered off when a mode is applied. | REQ7 | testInactiveDeviceStaysOff | - |
| LLR-CORE-13 | WHEN a new device is added, the MSH shall apply the current mode to it. | REQ7, REQ8 | testAddDeviceAppliesMode | 12 |
| LLR-CORE-14 | The MSH shall use the log message as the default failure notification type. | REQ9 | testDefaultIsLog | - |
| LLR-CORE-15 | WHEN a device fails, the MSH shall print a message for the selected notification type (log, alarm or SMS), e.g. "A SMS is sent (Light 2 failure).". | REQ9 | testScenarioStep27Sms, testAlarmNotification | 27 |
| LLR-CORE-16 | WHEN the user changes the notification type, the MSH shall keep watching all devices. | REQ9 | testSwitchTypeKeepsObservers | - |
| LLR-CORE-17 | The MSH shall provide the states Normal, High Performance, Low Power and Sleep. | REQ11 | testInitialState | 21, 22 |
| LLR-CORE-18 | WHEN the state changes, the MSH shall store the previous state in the state list. | REQ11 | testScenarioSteps21to23 | 21, 22 |
| LLR-CORE-19 | WHEN the user selects the previous or next state, the MSH shall restore that state from the state list. | REQ12 | testScenarioSteps21to23, testNextState | 23 |
| LLR-CORE-20 | WHEN a new state is selected after going back, the MSH shall discard the forward states. | REQ11, REQ12 | testNewStateClearsForward | - |
| LLR-CORE-21 | WHEN the user selects the current state again, the MSH shall not add a new entry to the state list. | REQ11 | testSameStateIgnored | - |
| LLR-CORE-22 | Changing the state shall not change the mode, and changing the mode shall not change the state. | REQ7, REQ11 | - | 24 |

## ui (flows implemented, menu in progress, dev3)

| ID | Requirement | REQ | Test | Scenario |
|---|---|---|---|---|
| LLR-UI-01 | The MSH shall display the main menu with items [1] to [10] at startup. | REQ1 | - | 1 |
| LLR-UI-02 | The MSH shall display the main menu again after every operation. | REQ1 | - | 2-31 |
| LLR-UI-03 | The MSH shall select menu items with a number key and device types with a letter key (L, D, C, T, S). | REQ3 | - | 5-31 |
| LLR-UI-04 | WHEN the user adds devices, the MSH shall ask for the device type first and then for the quantity. | REQ3, REQ8 | - | 5, 7, 9 |
| LLR-UI-05 | WHEN the user presses 8, the MSH shall display the manual and then the menu. | REQ2 | - | 3 |
| LLR-UI-06 | WHEN the user presses 9, the MSH shall display product and developer information. | REQ1 | - | 2 |
| LLR-UI-07 | WHEN the user presses an invalid key, the MSH shall print an error message and display the menu again. | REQ3 | - | - |
| LLR-UI-08 | WHEN the user presses 10, the MSH shall shut down and close the log file. | REQ1, REQ4 | - | - |
| LLR-UI-09 | WHEN the mode changes, the MSH shall display the selected mode, e.g. "Mode changed to Party". | REQ7 | - | 17, 19 |
| LLR-UI-10 | WHEN the user presses 1, the MSH shall display the state, the mode and the information of every device, including on/off and active/INACTIVE. | REQ1 | - | 4, 12, 16, 18, 20, 24 |
| LLR-UI-11 | The MSH shall let the user select the failure notification type. | REQ9 | - | 27 |
| LLR-UI-12 | WHEN the user removes a device, the MSH shall list the devices of the selected type before asking for the id. | REQ8 | - | 13, 15, 29 |
| LLR-UI-13 | The MSH shall print an "added" or "removed" message with the device names and ids after adding or removing, e.g. "Light 6 removed.". | REQ8 | - | 6, 8, 13, 15, 29, 30 |
| LLR-UI-14 | WHEN the user adds a TV, the MSH shall ask for the brand (Samsung or LG). | REQ3, REQ5 | - | 9, 11, 14 |
| LLR-UI-15 | WHEN the state changes, the MSH shall display the new state, e.g. "State changed to Sleep". | REQ11 | - | 21-23 |
| LLR-UI-16 | The MSH shall provide a way to trigger the simulated events (smoke detection, motion detection, device failure). | REQ9, REQ13, REQ14 | - | 25-27 |
| LLR-UI-17 | WHEN the camera detects motion while the security system is active, the MSH shall activate the alarm for 5 seconds, then turn on all lights in the system for 5 seconds, then display "A call is placed to Police.". | REQ13 | ui_test: Guvenlik akisi | 26 |
| LLR-UI-18 | Each step of the security sequence shall last a few seconds before the next step starts. | REQ13 | ui_test: Guvenlik akisi | 26 |
| LLR-UI-19 | WHEN the smoke and gas detector detects smoke or gas, the MSH shall activate the alarm for 10 seconds. | REQ14 | ui_test: Algilama | 25 |
| LLR-UI-20 | WHEN the user acknowledges the alarm with a key press within 10 seconds, the MSH shall skip the remaining steps of the detection sequence. | REQ14 | ui_test: Algilama alarm 10 sn icinde onaylanir | 25 |
| LLR-UI-21 | WHILE the alarm is not closed by the user, the MSH shall turn the lights on and off with a 1 second interval. | REQ15 | ui_test: Algilama isiklar yanip sonerken onaylanir | - |
| LLR-UI-22 | WHEN the user does not acknowledge the lighting, the MSH shall call the fire station. | REQ16 | ui_test: Algilama onay yoksa itfaiye aranir | - |
| LLR-UI-23 | WHEN more than one device of the same type is added, the MSH shall ask the user whether to copy the configuration of the first device to the next ones, and copy it if the answer is yes. | REQ10 | - | 6, 8 |
| LLR-UI-24 | WHEN a security or detection sequence ends, the MSH shall stop the alarm and return every light to the power state it had before the sequence. | REQ13, REQ14 | ui_test: Guvenlik akisi sonunda isiklar eski haline doner | - |
| LLR-UI-25 | The user shall not be able to interrupt the security sequence. | REQ13 | ui_test: Guvenlik akisi | 26 |

## Moved requirements

| Old ID | New ID | Reason |
|---|---|---|
| DEV-11 | UI-23 | devices provides clone(); the menu asks the question. |
| DEV-13 | UI-17 | The security sequence is implemented in ui (SecurityFlow). |
| DEV-14 | UI-18 | Same as above. |
| DEV-15 | UI-19 | The detection sequence is implemented in ui (DetectionFlow). |
| DEV-16 | UI-20 | Same as above. |
| DEV-17 | UI-21 | Same as above. |
| DEV-18 | UI-22 | Same as above. |

## Trace: REQ -> LLR

| REQ | LLRs |
|---|---|
| REQ1 | UI-01, UI-02, UI-06, UI-08, UI-10 |
| REQ2 | UI-05 |
| REQ3 | UI-03, UI-04, UI-07, UI-14 |
| REQ4 | COM-01, COM-02, COM-03, UI-08 |
| REQ5 | DEV-01..05, DEV-19, CORE-02, UI-14 |
| REQ6 | DEV-06, DEV-07, DEV-08, DEV-20, CORE-02, CORE-05, CORE-06 |
| REQ7 | CORE-01, CORE-07..13, CORE-22, UI-09 |
| REQ8 | DEV-19, CORE-03, CORE-04, CORE-05, CORE-13, UI-04, UI-12, UI-13 |
| REQ9 | DEV-09, DEV-10, CORE-14, CORE-15, CORE-16, UI-11, UI-16 |
| REQ10 | DEV-12, UI-23 |
| REQ11 | CORE-01, CORE-17, CORE-18, CORE-20, CORE-21, CORE-22, UI-15 |
| REQ12 | CORE-19, CORE-20 |
| REQ13 | DEV-21, DEV-22, UI-16, UI-17, UI-18, UI-24, UI-25 |
| REQ14 | DEV-21, DEV-22, UI-16, UI-19, UI-20, UI-24 |
| REQ15 | UI-21 |
| REQ16 | UI-22 |

## Open questions (team decides)

1. How is the security system activated? The menu has no item for it. Proposal: it is active while a camera is on.
2. Scenario step 14 selects Samsung but prints "LG TV added.". Proposal: treat it as LG and note it in the report.
3. TV messages differ: "Samsung Smart TV added." (step 9) and "Samsung added." (step 11). Proposal: one format, "<Brand> TV added.".
4. How does the user trigger simulated events from the menu (UI-16)? The devices side exists (detectMotion, detectSmoke, setInactive). Proposal: a hidden menu item [0] Simulate Event.
5. How is the China light selected (DEV-19)? Proposal: ask for the connector type when a light is added.
6. When is the notification type selected (UI-11): at startup or from the menu?

## Resolved questions

- Smoke and gas detector in the status screen: one device, "Smoke and Gas Detector 1" (DetectorSystemFactory, dev1).
- Owner of the security and detection sequences: ui (EmergencyFlow, SecurityFlow, DetectionFlow, dev3).
