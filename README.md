# Gear Indexer

[User guide with simulated screens](docs/user-guide.md)

See [the CYD tabletop enclosure](enclosure/README.md) for the parametric
OpenSCAD design, printing instructions and dimensional assumptions.

For a downloadable ST7789 factory image and browser installation instructions,
see [ESPHome Web deployment](docs/user-guide.md#install-with-esphome-web).

ESP32-2432S028R touchscreen dividing-head controller. This is open-loop software:
it cannot detect missed steps, coupling slip, a disconnected driver, or an emergency
stop. **Not hardware validated. Do not connect a machine until the board revision,
driver interface, pulse timing, travel limits, and independent safety circuit have
been verified.** See [Wiring](WIRING.md).

## Build and configure

Install PlatformIO Core or the VS Code PlatformIO extension. Run `pio run` and
`pio run -t upload`; use `pio device monitor -b 115200` for diagnostics. Libraries
and platform are pinned in `platformio.ini`. Display is landscape 320x240; touch
raw endpoints are in `src/DisplayTouch.cpp`. Adjust these for the physical panel;
check all four corners with motor power disconnected.

To build the ESPHome Web factory image locally, run
`pio run -e cyd-st7789 -t factory`. The output is
`.pio/build/cyd-st7789/gear-indexer-cyd-st7789.factory.bin`. This merges the
bootloader, partition table, boot app and application for installation at
offset `0x0`; the ordinary `firmware.bin` is not a factory image. The target
uses the `esp32dev` 4 MB, DIO, 40 MHz flash configuration in this project.
The [ST7789 wiring and safety limitations](#corrupted-display-or-uncertain-panel)
apply. The image is Arduino firmware, not an ESPHome device or an OTA update.

### Corrupted display or uncertain panel

The board's display controller cannot be identified reliably from a photo or the
CYD name alone. Some variants use ST7789 instead of ILI9341; a wrong controller
can cause mirrored, banded or partial output. The original ILI9341 application
remains `pio run -e cyd`. The alternative ST7789 application is
`pio run -e cyd-st7789`; it uses the common CYD2USB BGR/inversion configuration
from the [community setup](https://github.com/witnessmenow/ESP32-Cheap-Yellow-Display/blob/main/Examples/Basics/8-Buttons/platformio.ini).
It is a candidate, not confirmation of this board's controller.

With motor power disconnected and the external safety chain open, build and
install `diagnostic-ili9341` or `diagnostic-st7789` using the respective
`pio run -e diagnostic-ili9341 -t upload` or
`pio run -e diagnostic-st7789 -t upload` command. These display-only programs
do not initialize the motion controller and refuse to build with the wiring lock
disabled. The first eight seconds show a direct TFT pattern, followed by the
same red/green/blue blocks rendered via LVGL; an alternating square checks partial
updates. Both should show readable corner labels, correct colors and no bands.
If the direct pattern is bad, investigate controller selection, supply, wiring,
and display integrity first; if only LVGL is bad, the display integration needs
further investigation. A clean static test alone does not establish pulse timing,
touch calibration, machine safety, or real-world motion responsiveness. Select the
matching application environment only after checking the actual board, then verify
touch on all four corners and the main UI. Neither diagnostic was hardware tested.

The `cyd-st7789` application build enables STEP/DIR output on GPIO27/GPIO22 for
the user's requested motor test. The default `cyd` build and both diagnostics
remain locked. The flag is not board detection or a safety interlock. The user
has checked the wiring and voltages, but the firmware cannot verify them and
motor motion has not been hardware-tested by this project.

There is **no firmware-controlled driver ENABLE pin**: it must be handled by the
external circuit and independent safety chain. For an actual A4988, ENABLE is
active-low (high disables the outputs); verify the actual module and circuit.
Do not assume software STOP, startup, reset, or completion disables motor torque.
Hold the driver disabled independently during power-up and reset; STEP/DIR pin
levels before firmware initialization are not controlled by this software. The
firmware defers GPIO configuration until setup; the locked build leaves those
pins unconfigured by the motion controller. This is not electrical isolation.

Host-side motion arithmetic checks can be run with a C++17 compiler:
`g++ -std=c++17 -I include tests/indexer_tests.cpp src/GearIndexer.cpp src/SettingsValidation.cpp -o indexer_tests`
followed by `./indexer_tests` (or `indexer_tests.exe` on Windows). These checks
do not test the screen, NVS hardware, pulse timing, or the physical machine.
The mocked motion-control tests use
`g++ -std=c++17 -DBOARD_WIRING_VERIFIED=1 -I tests/mocks -I include tests/motion_tests.cpp src/MotionController.cpp src/SettingsValidation.cpp -o motion_tests`.
Mocked persistence tests use `g++ -std=c++17 -I tests/mocks -I include tests/settings_tests.cpp src/Settings.cpp src/SettingsValidation.cpp -o settings_tests`.
`tests/accelstepper_integration_tests.cpp` also exercises the actual pinned
AccelStepper 1.64 library against simulated Arduino pins, in both locked and
enabled configurations. These host checks cannot verify reset-time electrical
levels or real pulse timing.

## Operation

On each boot the physical position is unknown even if calibration is saved. The
controller uses a fresh, arbitrary relative origin for the session; it does not
home, measure or verify spindle position. Once calibrated, select Divisions or
Degrees, edit the value, and tap BACK or FORWARD once. Commands are rejected
while moving. The Moving indicator animates and STOP turns red during motion,
including settings tests. To start a new process, tap ZERO while stationary to reset the
displayed index and relative angle without moving or homing the spindle.
ZERO is not required for indexing and cannot clear a fault. Settings changes are staged until
Save; Cancel discards them. Enter effective STEP pulses per degree based on actual
motor/driver/mechanical measurements, not assumed motor parameters. Changing steps
per degree, backlash, or inversion resets the relative position, without moving
the motor. Direction inversion changes the physical DIR signal, not the meaning
of the controls.

The Settings screen's Test - and Test + buttons each command 50 pulses at the
draft speed and acceleration, even before calibration. After the test, the
relative position is reset. Test movement is subject to the same
wiring lock on builds where it is enabled and requires the independent external
safety chain. In `cyd-st7789`, either test button can command motion even before
calibration; do not press either until the test area and safety chain are ready.

In division mode, the zero-based index is relative to the most recently established
mode/value segment. Changing mode, division count, or degree increment preserves
the existing signed angular position; the next move starts a new segment. The
absolute commanded motor target is rounded, not an increment added repeatedly.
A full revolution changes the absolute motor target by the steps for 360 degrees,
returning to the same *angular* position, not to the original unwrapped step count.
The displayed angle is normalized to [0, 360). Mode, calibration and motion
parameters are stored in NVS on confirmed edits; position never is.

Backlash is the estimated angular slack converted to pulses on a commanded
direction reversal. These extra motor pulses do not change logical position. This
assumes a simple reversible drive with consistent slack and cannot compensate
unknown load-dependent effects. ZERO preserves the last commanded direction;
after a fault or other relative reset the initial slack direction is unknown.
Start with backlash zero and measure carefully.

STOP immediately ceases software step generation; the relative position becomes
unknown, so its counter is reset. It is not a controlled deceleration and is
**not an emergency stop**. A stopped move never resumes automatically.
Disconnect and independently disable motion hardware using a safety-rated physical
emergency stop designed for the machine. STOP also acknowledges displayed software
faults, but does not fix them or home the machine. Invalid calibration, wiring lock,
and unsafe numerical targets remain blocked. After a settings load or save
failure, motion and settings tests remain blocked until settings are saved
successfully. A first boot with no saved settings may also require an initial save.

## Safe first power-up

1. Disconnect motor power and leave the physical safety chain open. Verify the
   exact board's pin continuity and electrical interface, with an oscilloscope or
   logic analyzer as appropriate.
2. With the driver independently disabled, power the CYD separately and verify
   touch alignment and configuration limits. A reboot starts a new relative origin.
3. After the interface and independent E-stop have been tested, use low speed and
   acceleration and test unloaded motor motion with no cutting tool or workpiece
   nearby. Check polarity, pulse width, travel and E-stop. No automatic movement
   is intentionally commanded at startup, but the driver must remain disabled
   externally through startup and reset.
4. Calibrate using independently measured spindle rotation, save the effective
   steps/degree, and check several division cycles before use.

Loop-serviced step generation shares CPU time with display updates. Actual pulse
rates and jitter depend on the display and workload; the configured speed is a
maximum, not a real-time guarantee. This controller has no validated homing switch,
encoder, driver-enable output, closed-loop feedback, or automatic calibration.
