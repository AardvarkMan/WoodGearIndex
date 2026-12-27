# Wiring and safety

**Candidate mapping, not approval for an unidentified board revision.** The
[community CYD pin reference](https://github.com/witnessmenow/ESP32-Cheap-Yellow-Display/blob/main/PINS.md)
and [ESP3D board reference](https://esp3d.io/esp3d-tft/version_1x/hardware/esp32/sunton-28-2432/)
describe common single-USB resistive CYDs, not every clone. Obtain the actual
board schematic and check continuity against connector labels before wiring.
Sources disagree across variants; CN1 GPIO22 may be absent. P3 GPIO22 and any
CN1 GPIO22 are the same signal, not two outputs. Connector orientation varies.

| Signal | Common pin | Notes |
|---|---:|---|
| STEP candidate | GPIO27 | CN1 on common revision; verify |
| DIR candidate | GPIO22 | P3 on common revision; verify |
| ENABLE | unavailable | Must be independently managed externally |
| TFT SCLK/MOSI/MISO | 14/13/12 | GPIO12 is a boot strap; don't load or repurpose |
| TFT CS/DC/backlight | 15/2/21 | GPIO15 and GPIO2 are boot straps; 21 is not free |
| Touch CLK/MOSI/MISO/CS/IRQ | 25/32/39/33/36 | 39 and 36 are input-only |
| microSD SCLK/MOSI/MISO/CS | 18/23/19/5 | reserved; GPIO5 is a boot strap |
| Other | 0, 4, 16, 17, 34, 35 | boot, LEDs, serial, LDR or input-only/connector depending on revision |

GPIO26 and GPIO25 are used by common CYD peripherals; GPIO32 is touch MOSI;
GPIO34/35 are input-only, with GPIO34 commonly connected to a light sensor.
Do not use these as the originally suggested generic driver/encoder pins. No home
or encoder hookup is provided. Confirm no attached peripheral uses 22 or 27,
and verify reset/startup levels under power cycling. ESP32 GPIO is 3.3 V only;
never apply 5 V to it.

Use the stepper driver's actual manual and calculate its input thresholds and
current requirements. In particular, optocoupler inputs may need more current or
voltage than a GPIO can safely supply. Use a properly rated 3.3 V-compatible
buffer/line driver or optocoupler interface, appropriate current limiting, and the
driver vendor's recommended wiring. Confirm the pulse edge and at least 10 us
STEP high time are compatible with the selected driver; DIR setup/hold and
measured pulse timing must be checked for that driver. Avoid GPIO boot-time pulses
by ensuring the independent external enable remains disabled through startup.

The ST7789 application now enables STEP/DIR for the requested test, but it does
not wire or drive ENABLE. For an actual A4988, ENABLE is active-low: logic high
disables the output FETs and logic low permits them to operate. Confirm the
actual driver/module, signal voltage, and independent disable circuit before
use; do not connect ENABLE to an assumed CYD pin. The A4988 translator can
still respond to STEP while outputs are disabled, so do not treat ENABLE as
position feedback or software STOP. See the [A4988 datasheet](https://www.pololu.com/file/0J450/a4988-datasheet.pdf).
External hardware must keep the driver disabled during boot/reset and provide
the independent emergency-stop function. Software STOP does not disable torque.

Power motor and driver from their rated separate supply. Power the CYD from a
regulated compatible supply; never power the motor from an ESP32 pin. Provide a
signal reference/ground only as required by the chosen isolated or non-isolated
interface and driver manual; avoid defeating intended isolation or creating ground
loops. Size conductors, fuses, protective earth and enclosures for the installation.

Wire a physical, appropriately rated latching emergency-stop safety chain to
independently remove driver torque/energy or activate a certified safe-torque-off
input, in accordance with the machine's risk assessment and driver manual.
Consider stopping distance, stored energy, gravity and restart prevention.
The ESP32, touchscreen, software STOP, USB connection and GPIO must not be the
sole means of stopping hazardous motion.
