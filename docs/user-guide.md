# Gear Indexer user guide

[Install](#install-with-esphome-web) · [Getting started](#getting-started) · [Main screen](#main-screen) ·
[Keypad](#numeric-keypad) · [Settings and calibration](#settings-and-calibration) ·
[Status](#status-and-troubleshooting)

> **Safety:** The `cyd-st7789` application enables STEP/DIR for the requested
> motor test; the `cyd` application and diagnostics remain locked. The user
> reports checking wiring and voltages and has observed motor control, but
> pulse timing, the mechanical system and the complete independent emergency-stop
> circuit remain unverified.
> Do not operate a machine until a qualified person has
> assessed and verified the complete installation. The software STOP is **not**
> an emergency stop; a physical emergency stop must independently disable motion
> hardware. The firmware does not control driver ENABLE or disable motor torque.
> For an actual A4988, ENABLE is active-low and must be managed externally.
> See [Wiring and safety](../WIRING.md).

The generated screen images below are **simulated illustrations**, not device
screenshots or evidence of hardware operation. They are rendered from the
corresponding SVG artwork in `docs/images`; actual text size, colors and position
may vary.

## Install with ESPHome Web

The [GitHub Releases page](https://github.com/AardvarkMan/WoodGearIndex/releases)
provides a `gear-indexer-cyd-st7789.factory.bin` asset when a release is
available. This is an Arduino firmware image, not ESPHome firmware: ESPHome
Wi-Fi provisioning and Home Assistant features are not included.

**Before connecting USB or resetting:** disconnect motor power and independently
disable the driver with the external hardware safety chain. STEP/DIR can have
uncontrolled levels during reset. Software STOP does not disable torque and is
not an emergency stop. Keep the driver disabled through installation and restart.
This image enables STEP on GPIO27 and DIR on GPIO22; use it only after confirming
the exact board, ST7789 display and wiring. It is not suitable for an unverified
CYD revision merely because it has the same name.

**The current ESPHome Web local-file installer erases flash**, including saved
calibration and settings. Record settings before installing and reconfigure them
afterward; position is never restored. Other tools or future installer versions
may behave differently.

1. Download the factory `.bin` from the release and verify its SHA-256 against
   the published checksum. Do not select the application-only `firmware.bin`.
2. With the driver independently disabled, connect the CYD by a data-capable USB
   cable. Open [ESPHome Web](https://web.esphome.io/) in a browser supporting
   Web Serial, such as a current desktop Chrome or Edge.
3. Select **Connect**, choose the CYD serial port, and select the **Install**
   upload icon on the connected ESP device card. Do not select **Prepare for
   first use**, which installs different ESPHome firmware.
4. Choose `gear-indexer-cyd-st7789.factory.bin` and select **Install**. The
   installer writes the merged image at offset `0x0` and erases flash. Wait for
   completion and leave the driver disabled as the controller restarts.
5. Confirm the display and touch work, then re-enter and save the actual
   calibration and settings. Verify the complete safety chain and installation
   before enabling motion.

To produce the image locally instead, install PlatformIO and run
`pio run -e cyd-st7789 -t factory` from the repository root. The factory file is
created under `.pio/build/cyd-st7789/`. The underlying flash layout and merge
approach follow [ESP Web Tools' firmware preparation documentation](https://esphome.github.io/esp-web-tools/#preparing-your-firmware).
This browser installation procedure has not been tested on physical hardware.

## Getting started

1. Keep motor power disconnected and the external safety chain open. Power the
   display/controller from its appropriate separate supply.
2. Check that the display is readable and touch responds where expected. If not,
   consult [display troubleshooting](../README.md#corrupted-display-or-uncertain-panel).
3. The controller loads saved settings, but **does not restore a verified spindle
   position**. The first-time defaults are Divisions 32, degree increment 1,
   steps/degree 0 (uncalibrated), backlash 0, speed 400 steps/s and acceleration
   200 steps/s².
4. Once motion settings are valid, the controller accepts explicit indexing
   commands without a separate zero action. It starts with an arbitrary relative
   position; it does not home or determine the physical spindle position.

The following describes the intended interface after the installation and safety
system are independently verified. A user has reported motor control, but the
complete machine and its safety system have not been independently validated.
The enabled ST7789 build can produce STEP pulses following explicit test or
index commands, but cannot independently verify wiring or driver ENABLE.

## Main screen

![Simulated main screen showing 32 divisions and the wiring-locked status](images/main-screen.png)

*Simulated main screen; the example shows a locked build, not the enabled ST7789 build.*

| Control or display | Purpose |
|---|---|
| **Mode** | Toggle between Divisions and Degrees. |
| **Edit** | Open the keypad for the current mode's value. |
| **Divisions** / **Deg** | The selected division count or degree increment. |
| **Index** / **Rel** | Zero-based index in Divisions mode, plus relative angle; Degrees mode shows relative angle only. Angle is normalized to 0–360 degrees and is not an absolute physical position. |
| **Increment** | The angular change requested per button press. |
| **BACK** / **FORWARD** | Request one increment in the chosen direction. Locked, uncalibrated, faulted or already-moving controllers cannot accept an indexing move. |
| **ZERO** | While stationary and without a latched fault, reset the index and relative angle for a new process. It does not move or home the spindle and is not required before indexing. |
| **Settings** | Open calibration and motion settings. |
| **STOP** | Stop step generation and reset relative position if moving; also acknowledge displayed faults. A fresh command is needed to move again. This is not a controlled stop or an emergency stop. |

### Select a division or angle

Tap **Mode** until the desired mode is shown, then tap **Edit**. For 32
divisions the displayed increment is 11.25 degrees. In Degrees mode enter a
positive increment, such as 0.5 degrees. See [Numeric keypad](#numeric-keypad).

Changing mode or editing a value preserves the signed logical angle. It starts a
new index segment at the current position; in Divisions mode the displayed
zero-based index is relative to that segment. A complete division cycle returns
to the same angular position after one revolution, not the same unwrapped motor
step count.

To begin a new process at the current spindle position, tap **ZERO** while
stationary. This resets the software index and relative angle without moving the
motor or determining its physical position. It does not clear a fault; inspect
and resolve the fault, then use **STOP** instead.

### Request a move

Only after the complete machine and independent safety chain have been verified,
calibration is valid and motion is enabled by the responsible
installer: tap **BACK** or **FORWARD** once, then wait for **Moving** to end before
the next command. Conflicting controls are disabled during a move. The displayed
position changes after commanded step output completes; it is not feedback from
the spindle.

![Simulated main screen during motion with a red STOP button](images/moving-screen.png)

*Simulated animation frame, not evidence of physical rotation.* During a move,
the dots after **Moving** cycle and **STOP** turns red while remaining available.
Settings test moves similarly animate their message and show a red **STOP**.
Both return to their normal appearance when motion stops.

If software **STOP** is used during a move, the relative counter resets and the
move does not resume automatically. Inspect the machine and resolve the cause
before any further operation. **STOP** also clears a displayed fault indication;
it does not repair hardware or confirm that a fault has been resolved.

## Numeric keypad

![Simulated decimal numeric keypad with a prefilled degree value](images/keypad.png)

*Simulated keypad in Degrees mode. The decimal key is blank for integer divisions.*

The current value is prefilled. Tap **C** to clear it, enter the new value and
tap **OK**. The backspace key removes a character; **Cancel** retains the old
value. If the screen says “Enter a valid value in range,” correct the entry and
try again. Empty or invalid entries are not accepted.

| Field | Accepted range |
|---|---|
| Divisions | Whole numbers 1–1,000,000 |
| Degrees per move | 0.000001–360 degrees |
| Steps/degree | 0.001–1,000,000 pulses per degree |
| Backlash | 0–10 degrees |
| Speed | 1–1,000 steps per second |
| Acceleration | 1–10,000 steps per second² |

Mode and main-screen value edits are saved when confirmed. In Settings, keypad
edits remain **drafts** until the screen's **Save** button is pressed.

## Settings and calibration

![Simulated calibration and settings screen with default values](images/settings-screen.png)

*Simulated settings screen with example default values. Test motion is enabled in the ST7789 application.*

Tap **Settings** on the main screen. Tap a value to edit it; **Direction** toggles
between normal and inverted. **Save** validates and stores the settings;
**Cancel** discards the drafts. An error on the screen means the save did not
complete successfully.

- **Steps/deg** is the measured effective driver STEP pulses per degree of
  spindle rotation, including the actual drive and gearing. No motor step count,
  microstepping or gear ratio is assumed. The first-time value 0 is not valid
  calibration. There is no guided calibration wizard; obtain a measured value
  using an independently safe, verified procedure and enter it here.
- **Backlash** is a degree estimate used for extra motor pulses on a commanded
  reversal, without adding them to the logical angle. It is not feedback and
  cannot guarantee accurate compensation. Start at zero.
- **Speed** and **Accel** are pulse-rate and acceleration limits, not guarantees
  of achieved timing. **Direction** reverses the physical direction signal.
- **Test -** and **Test +** request 50 pulses in either direction at the draft
  speed and acceleration, even without calibration. They are blocked in locked
  builds but enabled in the ST7789 application. They require a clear machine;
  after a completed test the relative counter is reset.
  Settings-screen **STOP** stops an active test in software.

Saving changes to steps/degree, backlash or direction resets the relative
counter without moving the motor. Settings are retained across power cycles,
but position is not.

## Status and troubleshooting

| Status | Meaning / action |
|---|---|
| **Wiring locked** | A locked build prevents software movement; it does not prove that the wiring or safety chain is correct. The ST7789 application is not locked. |
| **Invalid settings** | Settings are invalid; inspect them before using motion. |
| **Not calibrated** | Enter a valid measured steps/degree value and save. This may be hidden by the higher-priority wiring-locked status. |
| **Ready** | Software prerequisites are met; this is not confirmation of physical position or machine safety. |
| **Moving** | A move is being serviced; wait for completion. |
| **Save failed** | Settings could not be saved. Press STOP to clear the fault, then resolve the storage issue and save settings successfully. |
| **Save required** | Settings could not be loaded or saved, or no saved settings exist yet. Motion and settings tests remain blocked until settings are saved successfully. |
| **Target limit** | The requested angle or absolute step target exceeds numerical limits. |
| **Motion limit** | The requested motor target or distance cannot be represented safely. |

Only one status is shown at a time: **Moving**, then the latched fault reason,
then **Wiring locked**, **Invalid settings**, **Not calibrated**, and **Ready**.
A move requested before calibration or with a locked build leaves the prerequisite
status visible. A latched fault still requires investigation; **STOP** clears
the indication but does not remove the lock, repair settings, or bypass numerical
limits. Pressing STOP while stationary does not reset the relative position.

The system is open-loop: missed steps, slipping couplings, loss of driver power,
and an external emergency stop can make the displayed position wrong. An
emergency stop is not monitored by the controller. After any such event, inspect
the machine and establish a safe physical starting position before further motion.
There is no validated homing switch, encoder or automatic calibration.
