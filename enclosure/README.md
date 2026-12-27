# CYD tabletop enclosure

This enclosure for a 2.8-inch ESP32-2432S028R has a rear shell, face-down-
printing bezel with removable PCB retention clips, a separate tilted stand, and
a removable internal fan. The shell has one integral grille at the exterior
of the inlet wall; the fan mounts inside immediately behind it. There is no inner grille or separate fan-guard part. The default screen plane
is 30 degrees
above the tabletop; change `tilt_angle` and reprint the stand to change it.
The shell and bezel do not depend on the angle. The 40 mm fan mounts inside
the left/inlet wall, behind the exterior grille. A 5.5 mm barrel-jack
connector
mounts on the opposite wall. The floor has adjustable low-profile mounts and
shallow cable guides for the A4988/adapter and buck converter. A low baffle
separates their floor zones while leaving a top airflow path and a wire notch.
The rear shell face has a square motor-connector passage and an internal
cable-tie anchor for a sleeved wire bundle.

**This is an unverified, measurement-driven starting point, not a confirmed
hardware fit.** CYD variants, display offsets, connectors, driver adapters,
and fans differ. Measure your own parts and print a fit test before committing
to a complete enclosure. No electronics or fasteners are included.

![Removable stand and transparent component assembly](preview.png)

![Front bezel with the configurable enable-toggle hole](enable-switch-preview.png)

![Nominal 70 x 50 mm screen and PCB positioned flush with the bezel front](screen-fit-preview.png)

![Switch body and clearance with approximate CYD and fan envelopes](switch-clearance-preview.png)

![Component layout from above](layout-preview.png)

![Shell interior including M3 seats, component mounts and cable guides](mounting-preview.png)

![Rear motor connector opening](motor-entry-preview.png)

![Inside view of the opening and adjacent motor cable-tie anchor](motor-anchor-preview.png)

![Integral exterior inlet grille with the fan mounted inside](integral-guard-preview.png)

## Reference dimensions and assumptions

All dimensions are in mm. Supplied dimension images and published references
inform some defaults, but no physical parts have been measured or fit-tested.

| Item | Default or assumption | Source / action |
| --- | --- | --- |
| CYD PCB | 86 x 50 | [ESP32-2432S028R product document](https://manuals.plus/m/e3fb0ac1aadea6cf589c6bbe1a45d411879331d384e47c5361a471a6997911ab) lists module size as 86 x 50. Measure the actual PCB, including overhanging connectors. |
| Display panel | 70 x 50 x approximately 3 | User-supplied outer screen dimensions. The full panel passes through a 70.5 x 50.5 opening with 0.25 clearance per side. The panel is assumed centered on the PCB; measure its offset. |
| Active display | 57.6 x 43.2 | Same product document gives this active area; it is not the physical panel outline or bezel cutout. Verify the actual unit. |
| PCB to bezel | PCB back 1.6 behind bezel underside; clip posts project 1.8 | Assumes the 3 mm panel sits in front of a separate 1.6 mm PCB and an electrically insulating clip cushion compresses to 0.2 mm. These stack dimensions are unverified. |
| PCB retention | Four separate 14 x 5 clips on bezel posts outside the PCB | Clip contact areas are assumed safe and flat, not universal CYD mounting points. Check the actual PCB back for components, solder joints, traces and connectors. |
| Driver carrier | 15.24 x 20.32 | [Pololu A4988 carrier specifications](https://www.pololu.com/product/1182/specs), 0.6 x 0.8 inches. An adapter, heatsink, sockets and wiring will be larger; measure them separately. |
| Fan | 40 x 40 x 10; 32 x 32 mounting pitch; frame holes dia. 3.5; nominal 24 V, 0.06 A; 150 mm leads and 2.50 mm 2-pin terminal | Supplied fan mechanical drawing (40.0 +/-0.5, 10.0 +/-0.5, 32.0 +/-0.5, holes dia. 3.5 +/-0.2, leads 150 +/-10). The model uses 4.5 mm printed clearance holes to allow for drawing tolerances. `fan_opening_diameter=32` is a provisional airflow cutout, not dimensioned in that drawing. Confirm actual fan, connector, wire exit and airflow arrow before printing. |
| Panel jack | 12 hole diameter, center `[y=67, z=26]`, 15 body diameter, 20 body length | Rough visual estimates only. The 5.5 mm plug size does not determine the panel thread/hole. Measure bushing, nut, anti-rotation features, terminal block and insertion direction. |
| Motor connector and wires | 13 mm wide x 5 mm tall connector; four 1.5 mm diameter individual wires; default 14.5 x 14.5 mm square opening | Supplied dimensions; confirm the connector's largest projection and measure the actual protected bundle and sleeve before printing. The default 5 mm bundle value is only a placeholder, not a measured or calculated bundle diameter. |
| Enable toggle | 6.3 mm hole at front-view `[x=15.5, y=15]`; assumed 13 x 13 x 13 mm rear body, plus 5 mm terminal depth and 0.5 mm clearance | Supplied drawing specifies 6–6.3 mm panel hole, 24-degree throw, 10 mm lever, 9 mm upper bushing, 10–13 mm body/bushing depth, 13 mm body/terminal width and 5 mm terminal spacing. The square footprint, extra terminal depth and clearance are assumptions; measure the actual switch and connections. |
| Buck converter | 45 x 23 board envelope, 14 component height, center `[x=105, y=38]`, configurable 30 x 16 hole spacing | User-supplied LM2596 dimension image labels 45 x 23 mm and tallest component 14 mm. Mounting-hole locations are **not specified** by the image; spacing and posts are tentative. Measure terminals, hole pattern and safe screw locations. Mounting can use the hole posts or tape pads. |
| Stepper-driver board | 42 x 42 board envelope, nominal 15 mm height, center `[x=40, y=42]`, tentative 34 x 34 post spacing | Corrected user-supplied envelope. The image/message does not identify whether 15 mm is total height including the PCB or component height above it; the model conservatively treats it as above the 1.6 mm PCB. Hole spacing is not specified; measure before using posts. |
| Stand screws and washers | Four M3 machine screws and washers no larger than 10 outside diameter | Shell holes are 3.4 diameter, with 10 diameter flat internal washer seats. Measure the printed holes and actual hardware. |
| Stand insert | M3 heat-set insert, nominal 4.2 outside diameter and no more than 5.2 long | Placeholder only: use the insert manufacturer's specified hole diameter and depth, and print a test coupon. |

In the front view, X=0 is the left edge and Y=0 is the lower edge. The
default 6.3 mm enable-switch hole at `[x=15.5, y=15]` sits in the lower-left
margin, outside the display window, nominal PCB outline and bezel screw-hole
areas, and away from the side-wall fan inlet. Adjust
`enable_switch_hole_diameter`, `enable_switch_center_x` and
`enable_switch_center_y` to match the actual toggle; this is the left side
opposite the USB connectors in the requested front view. The body proxy is
13 x 13 x 13 mm, with a provisional 5 mm extra terminal/wire depth and
0.5 mm per-side clearance, controlled by `enable_switch_body_width`,
`enable_switch_body_height`, `enable_switch_body_depth`,
`enable_switch_terminal_depth` and `enable_switch_clearance`. The drawing's
5 mm terminal spacing is not terminal length; the extra 5 mm depth is an
assumption. The assembly preview shows the body and its translucent
keep-out, which are visualization only and not printed. Assertions check
the keep-out against nominal walls, CYD outline, corner bosses and fan body;
they do not check actual connectors, terminal shapes, mounting nut, lever,
electrical insulation or wires. The default keep-out leaves only 0.5 mm
between the nominal body and both the PCB outline and the fan frame in
plan view, so additional clearance may require a different layout or shell
dimensions. Measure and physically verify all clearances before printing.

The square motor connector opening is on the outside rear face opposite the
display, near its middle at `[x=69.75, y=42]`. It is offset 3.75 mm from
the shell center so its default 14.5 mm square clears the nominal driver PCB.
`motor_opening_size`, `motor_opening_x` and `motor_opening_y` are adjustable;
the default gives 1.5 mm nominal width clearance over the supplied 13 mm
connector, before printer tolerance or any edge protection. The minimum
accepted square size is 14 mm. Verify the complete connector passes with its
housing and any locking tab; enlarge as needed.

An integral internal tie-anchor block sits 2 mm past the opening. Feed the
connector through first, then route the four wires together inside a suitable
protective sleeve and secure the **sleeved bundle**, not the individual bare
conductors, across the top of the block. Feed a cable tie through its tunnel
and over the sleeve; fit, tighten and pull-test without crushing insulation.
`motor_anchor_width`, `motor_anchor_length`, `motor_anchor_height`,
`motor_anchor_spacing`, `motor_tie_slot_width` and `motor_tie_slot_height`
control the anchor. `motor_bundle_diameter` is an editable 5 mm placeholder
used for a width check, not a measurement; determine the actual bundled and
sleeved diameter and bend radius. Deburr the square opening and fit suitable
abrasion protection that still allows the connector through. This is a
provisional tie restraint, not a rated cable gland or tested strain relief.
The 2 mm web between opening and anchor and the printed layer bonds must be
tested for the expected pull direction and force.

The opening and anchor avoid the nominal driver and buck board outlines,
fan envelope, jack terminal keep-out, baffle and stand screw seats; the
opening also avoids the modeled stand ribs and crossbars. The baffle is
shifted to x=80 to make room. The opening is intentionally within the
driver's provisional wiring keep-out because the motor wires must reach that
board. The CYD projects above the opening; connector depth, wiring, lever and
actual terminal positions are not modeled, so verify their paths, insertion
access and clearance from the PCB and fan before printing. Keep the sleeve
and tie away from moving blades and the airflow path.

The stepper driver's reported board envelope is now 42 x 42 x 15 mm, replacing
the earlier incorrect package dimensions. The model uses an assumed 1.6 mm
PCB thickness and treats the 15 mm as height above the board, so its visual
stack is 16.6 mm before standoffs. Confirm whether the 15 mm includes the PCB;
if it does, reduce `driver_component_height` accordingly. Board-size
tolerance, connector keep-out, wire keep-out and vertical clearance are
configurable with `driver_board_tolerance`, `driver_connector_clearance`,
`driver_wire_clearance` and `driver_height_clearance`. The default connector
and wire margins are only provisional: measure the real connectors, wire
bend radii and terminal access before finalizing placement.
The XY spacing assertion uses the board tolerance plus the larger of the
connector and wire margins on the driver side.

The nominal shell interior is 127.2 x 79.2, with a 52-deep exterior and
2.4 walls. The PCB back is nominally 1.6 mm behind the bezel underside
under the assumptions above. The board and component envelopes in the assembly preview are visual
placeholders, not exact board models. Four floor posts are provided for the
buck and driver; set their centers, envelope, hole spacing, standoff and
pilot parameters to match the actual hardware. The buck defaults to 2 mm
pilot holes for M2 self-tapping screws (`buck_mount="holes"`); select
`buck_mount="tape"` for four flat adhesive pads if the module has no safe
matching holes. Driver posts use tentative 34 x 34 mm spacing and the
analogous `driver_*` parameters. Verify
that holes avoid copper, terminals and exposed contacts; add suitable
insulating washers/standoffs.

The 10 mm-high low baffle is a thermal/airflow guide, not a fire barrier or
electrical partition. The default 5 V route passes around its low end; a
notch is available for custom routes that cross the baffle. Air is intended
to pass above it from the fan toward the opposite-wall vents. The baffle is
not a sealed divider or a verified thermal barrier.
The shallow floor grooves (`wire_route_24v_driver`, `wire_route_24v_buck`,
`wire_route_5v_cyd`, `wire_route_24v_fan`) are routing suggestions, not wiring insulation or
strain relief. Edit each XY waypoint list to match actual terminal locations.
The `wire_route_width` and `wire_route_depth` parameters control groove size;
an assertion prevents cutting through the floor. Keep wiring clear of the
fan, hot driver, screws and all exposed contacts. Separate tie anchors are
provided near the jack and fan entry as secondary restraints; add a correctly
sized gland or grommet at the cable entry as needed.

The fan preview uses `fan_size`, `fan_body_thickness`, `fan_hole_spacing`,
`fan_screw_diameter` and `fan_opening_diameter`. The fan body mounts inside
the shell, immediately behind the left inlet wall. `fan_center_y` and
`fan_center_z` set its center. One grille is integrated into the exterior
inlet wall; there is no grille behind the fan. `fan_guard_pitch` and
`fan_guard_rib_width` control its ribs, with a default clear opening of about
1.5 mm. Its strength, finger protection and airflow restriction have not
been tested; it is not a certified safety guard. The fan can be serviced by
removing its fasteners and lifting it out through the open shell after
removing the bezel; the exterior grille remains attached. The
`fan_opening_diameter` remains a provisional airflow cutout dimension, not a
fan-drawing measurement. The jack hole is on the opposite side wall;
`power_jack_diameter`, `power_jack_center_y`, and `power_jack_center_z`
control its hole size and position. `power_jack_body_diameter` and
`power_jack_body_length` and terminal-block dimensions define the
visualization proxy. `power_jack_terminal_clearance` draws a rough visual
keep-out, not a code-compliant electrical clearance. Confirm the internal
jack body, terminals and required electrical spacing before using the default
position. The visualization defaults to a 12 x 16 x 12 terminal envelope
with a 6 mm clearance margin, also unmeasured.

The screen opening is a **full-panel through-opening**, not a smaller window
or a front retaining ledge. With the assumed stack, the 70 x 50 x 3 panel
front sits at the bezel front plane, with its back at the 3 mm bezel
underside. A separate 1.6 mm PCB sits behind the panel. Four posts outside
the board project 1.8 mm from the bezel underside; four separately printed
clips bridge from those posts to the PCB back. Their contact faces stand
0.2 mm away from the nominal PCB back for a compressed, electrically
insulating cushion. Place the board before installing the clips. The screen
is assumed securely attached to the PCB; if it is loose, or if safe PCB
contact points are unavailable, redesign the retention instead of loading
the glass. Clip pressure, screw fit and actual board placement are untested.

Set `screen_width`, `screen_height`, `screen_thickness`,
`screen_edge_clearance`, `pcb_thickness` and `pcb_mount_tape_thickness` to
the measured assembly. `board_to_bezel_gap` and `pcb_post_height` are derived
from this stack. The current model requires the screen thickness to be at
least the bezel thickness; a thinner panel needs a redesigned PCB recess.
Measure whether the reported approximately 3 mm is the panel alone or the
entire panel/PCB stack. If it includes the PCB, these defaults are invalid.
The screen offsets are relative to the PCB center in the assembled shell:
positive X points toward the jack side and positive Y toward the high end of
the tilted stand. Adjust `window_offset_x`, `window_offset_y`, board size
and clip contact positions to match the real board. Clip cushions must
contact safe, flat PCB areas without components, traces or solder joints,
and must not force or press on the display. Screen, PCB and clip placement
are untested.

## Export and print

The ready-to-slice files in [`exports`](exports/) use the current default
parameters, including the 6.3 mm toggle hole, 14.5 mm square motor opening
and 30-degree stand. STL is unitless: import at **millimeter scale**.
Print one shell, one bezel, four identical screen clips and **one** of the
two alternative stands:

| File | Print orientation and approximate bounding size (mm) |
| --- | --- |
| [`shell.stl`](exports/shell.stl) | Rear face down; 132.1 x 84 x 52. The extra 0.1 mm is the exterior fan grille overlap. |
| [`bezel.stl`](exports/bezel.stl) | Face down with PCB posts upward; 132 x 84 x 4.8. |
| [`screen-clip.stl`](exports/screen-clip.stl) | Flat; 14 x 5 x 1.6. Print four. |
| [`stand-insert.stl`](exports/stand-insert.stl) | Rib side down; 49 x 72.75 x 118. Blind holes for M3 heat-set inserts. |
| [`stand-pilot.stl`](exports/stand-pilot.stl) | Rib side down; 49 x 72.75 x 118. Alternative blind holes for tapping M3 x 0.5. |

These are fixed geometry, not automatically updated when parameters change.
After measuring the real hardware, adjust the source and re-export the needed
parts; in particular, verify connector and sleeve passage, the switch body
and terminal clearances, and insert dimensions before committing to a full
print. The printed tie anchor is not certified strain relief.

Open `cyd_tabletop.scad` in OpenSCAD. Select `part` as `shell`, `bezel`,
`screen_clip`, or `stand`, render with F6, and export each part separately
as STL. The exterior
fan grille is integral to `shell`; no separate guard print is needed.
`assembly` is a
visualization, not a printable combined STL. Example command line:

```text
openscad -o shell.stl -D 'part="shell"' cyd_tabletop.scad
openscad -o bezel.stl -D 'part="bezel"' cyd_tabletop.scad
openscad -o screen-clip.stl -D 'part="screen_clip"' cyd_tabletop.scad
openscad -o stand-insert.stl -D 'part="stand"' -D 'stand_mount="insert"' cyd_tabletop.scad
openscad -o stand-pilot.stl -D 'part="stand"' -D 'stand_mount="pilot"' cyd_tabletop.scad
```

The enlarged 52 mm shell depth and component envelope parameters are
configurable in the SCAD source. `part="assembly"` shows the removable stand,
translucent shell and bezel, the internal fan behind the integral exterior
grille, plus rough jack,
driver and buck envelopes.
`part="layout"` is a top
view of the shell and component layout without the stand or bezel.
`part="switch_fit"` is a non-printable inspection view of the bezel, the
switch body and keep-out, and approximate CYD and fan envelopes.
`part="screen_fit"` shows the nominal flush panel and PCB against the bezel.
The proxies do not replace a full hardware fit test.

Choose **one** stand version: `insert` provides blind holes for M3 heat-set
inserts; `pilot` provides blind holes to tap M3 x 0.5 directly into plastic.
The stand is always printed separately and screwed to the rear of the shell;
neither version changes the shell. Set `stand_insert_diameter` and
`stand_insert_depth` for the actual insert, or `stand_pilot_diameter` and
`stand_pilot_depth` for the tap and printed material. The defaults are 4.2 x
5.2 deep and 2.5 x 7 deep respectively. `stand_clearance_diameter` controls
the four shell holes independently; its default is 3.4.

The bezel export includes the configurable enable-toggle hole. Verify the
selected switch's threaded bushing diameter, mounting depth and rear-body
clearance against the CYD and connectors; a nominal 6.3 mm panel hole does not
guarantee that every switch will fit.

The shell exports rear-face down with the exterior inlet grille integrated;
inspect its narrow ribs and the fan screw holes for complete layers and clean
openings.
Use PETG or another suitable temperature-rated material; PLA can soften in
warm service. Start with a 0.4 nozzle, 0.2 layers, 3-4 perimeters, 4-5
top/bottom layers and 20-30% infill. Print clips flat and inspect their
strength, holes and PCB contact faces. The tie-anchor tunnel and horizontal
holes may need bridging support or cleanup; use support where the slicer
requires it and keep support out of blind stand holes and component pilots.
The stand holes are sideways/sloped in its print orientation, so check
bridging, hole roundness, and support removal. Inspect the tall stand for bed
adhesion and add a brim if needed. Confirm the fan and driver remain within
their actual temperature limits during operation.

## Assembly and fitting

1. Measure the complete CYD stack and mark the active window relative to the
   PCB center. Check all four clip contact points, USB/SD access, cable bends,
   connectors, fan, driver adapter, buck converter and jack. The enclosure has **no dedicated
   USB or SD cutout**: add a correctly located opening if needed.
2. Print and trial-fit the bezel before the other parts. Verify the 70 x 50
   panel passes through the opening and its front is flush, with no glass
   pressure. Place the board into the opening from the rear and verify that
   the four posts clear its edges. Add a suitably sized electrically
   insulating, temperature-rated cushion of the measured compressed thickness
   to each clip's PCB contact area. Install four clips over safe PCB areas
   with M2 self-tapping screws, rotating two clips 180 degrees for the
   opposite side. Confirm the panel is securely attached to the PCB; there
   is no front ledge. Do not bend the board or press on the glass. Use a
   different retainer if safe clip contact is unavailable.
   The posts have 1.6 mm starting pilots, 4 mm deep, with 0.8 mm of nominal
   material remaining under them. Measure screws and test a pilot coupon.
   An M2 x 5 mm screw through the 1.6 mm clip would nominally engage 3.4 mm,
   but verify it will not bottom out or break through the front face.
   The front-view left toggle hole is nominally 6.3 mm at `[x=15.5, y=15]`.
   Test the actual switch and its nut before installing the PCB; verify its
   rear body, terminal connections and wire bend clear the board edge,
   fan and USB/connectors. Check the lever throw and nut/tool access.
3. Before installing electronics, prepare the four blind stand holes: either
   install correctly sized heat-set M3 inserts flush with the sloped mounting
   surface, or carefully tap the pilot holes M3 x 0.5. Keep heat away from
   wiring and avoid melting through the ribs. Place the stand against the
   shell's outside rear face; the hole patterns coincide. From **inside the
   shell**, insert four M3 machine screws with washers through the clear
   holes and into the stand. Each washer rests on a flat 10-diameter internal
   seat; the seats are not countersinks. Start by hand and tighten gently.
   The clip-post side of the bezel faces into the shell.
4. Verify the panel-jack hole against the measured bushing, nut and anti-
   rotation feature. Fit the jack, insulate its terminals, and keep the 24 V
   input and motor-driver wiring separate from the buck's 5 V output wiring.
   The assembly assumes the jack's 24 V output is wired to the driver supply
   terminals and buck input, and that buck 5 V output feeds the CYD; verify
   polarity, current ratings, fuse protection and actual circuit before use.
5. The exterior inlet grille is integral to the shell. Place the 24 V fan
   inside, immediately behind the grille, and secure it through the aligned
   wall and fan-frame holes. Choose through-fasteners/nuts or fan-compatible
   screws after measuring the actual stack. The nominal wall-plus-fan grip
   stack is 12.4 mm (2.4 mm wall + 10 mm fan), before washers/nuts; there is
   no inner grille. Ensure all fasteners, nuts and wiring clear the rotor.
   The provided drawing indicates 24 V, 0.06 A, red positive/black negative,
   150 +/-10 mm leads and a 2.50 mm 2-pin connector; confirm polarity and
   connector clearance. Align the fan's marked airflow arrow so air enters
   the left wall and exits the opposite vents. Mount the buck converter on
   its post pattern or, if needed, its adhesive pads. The corrected 42 x 42 mm
   driver board uses its separate post pattern only after confirming the
   tentative hole spacing. Keep boards apart, screws
   clear of the removable stand fasteners, and terminals clear of the fan path.
6. Route the jack-to-driver, jack-to-buck, buck-to-CYD 5 V, and 24 V fan
   leads using their separate shallow guides. Edit route points as needed;
   the fan lead guide is only a suggested path to a 24 V distribution point,
   not an instruction to connect it to a motor output. Do not pinch
   insulation in the baffle notch. Secure incoming cables with the nearby
   tie anchor around the cable jacket and a properly matched strain-relief
   gland or grommet.
   Pass the motor connector through the rear square opening, protect the
   bundle with a sleeve and secure that sleeve to the nearby dedicated
   anchor with a cable tie. Verify the connector seats fully and that the
   tie does not bear on individual wires or their terminals.
7. Close the bezel with four approximately M2.5 x 10
   self-tapping screws into the blind corner pilots. Confirm screws do not
   bottom out and clips do not damage the board.

The stand screws pass through a nominal 4.4 thickness of shell and raised
seat, plus the washer. Measure that stack and select screws whose protrusion
provides sufficient thread engagement **without bottoming in the insert or
blind hole**. For example, an M3 x 8 screw with a 0.5 washer would nominally
protrude 3.1 into the stand, but verify your actual insert, washer and print.
The blind hole depth is not necessarily the usable insert thread depth.
Use nonconductive insulating barriers and clearance wherever screw heads or
washers might approach electronics.

The shell's bezel-closing corner pilots remain 2.0 diameter and 10 deep, with
3.2 clearance holes in the bezel, before printer shrinkage; these are
separate from the clip pilots and M3 stand mounts. Test
both types of holes on a scrap coupon and drill or ream carefully to match
the actual hardware; do not force or split printed material. Check the stand
mounting holes remain blind after cleanup, and test thread engagement and
strength before loading the enclosure. Open or file the jack hole and fan
holes as required; panel hardware may need a keyed flat or slot.
Any added cable slot should be deburred, fitted with a grommet or gland, and
kept away from screw bosses and fan blades. Avoid drilling with electronics
installed. Check openings and bridges after printing.

## Measure-before-print checklist

Measure these parts with calipers and update the named parameters before
printing the complete shell:

- Fan: the supplied drawing specifies a 40 x 40 x 10 mm frame, 32 x 32 mm
  pitch and dia. 3.5 mm holes, all with stated tolerances; check those
  dimensions on the actual unit, plus fan opening/frame obstruction, screw
  length, external-grille clearance, wire exit and airflow direction.
- Enable toggle: measure bushing and mounting-nut dimensions and depth,
  rear body footprint and depth, terminal protrusion, insulation, wire bend
  and lever travel. Confirm the assumed clearance from the fan and CYD.
- Barrel jack: threaded bushing diameter/length, anti-rotation/keyed shape,
  retaining nut clearance, terminal block dimensions, body protrusion and
  exact side-wall center `[y,z]`. Do not infer the panel hole from the 5.5 mm
  plug designation.
- Buck: PCB outline and thickness, all four mounting-hole centers, safe
  screw diameter, tallest parts, terminal blocks and wire bend radius.
- Stepper driver: verify the corrected 42 x 42 x 15 mm envelope, measure
  mounting-hole centers, connector projection, wire bend radius and actual
  board thickness. Confirm whether 15 mm is total height including the PCB
  or height above it, then update the `driver_*` clearance and height values.
- CYD: verify the panel's 70 x 50 x approximately 3 mm dimensions, whether
  that thickness includes the PCB, panel offset and secure attachment to the
  board, PCB thickness and outline, clip contact points, cushion and screw
  fit, connector access and cavity-facing component heights.
- Harness: insulation diameter, bend radius, jacket entry location, cable
  tie/gland size, path clearances and any exposed contact clearance.
- Motor connection: connector maximum width, height, depth and locking-tab
  projection; sleeve and bundled-wire diameter; tie size; bending clearance
  and required pull resistance. Verify the actual rear opening, anchor web,
  stand clearance and protected wire route before use.

Print a small hole/pilot coupon and a component-mounting section first. Test
board seating, screw fit, wire access, external-grille strength, airflow,
insulation clearance and the removable stand with the actual fasteners. Only
then print the full enclosure. Guard strength, airflow restriction, thermal
performance and hardware fit are not physically verified by the CAD render.

## Electrical and thermal safety

Ventilation, the low baffle and tie anchor do not make hazardous wiring safe.
Use an appropriately rated external low-voltage supply, fuse and wiring,
insulate exposed connections, and secure cables independently of solder
joints. Do not put mains wiring in this enclosure. Keep wiring clear of the
fan and do not rely on the single integrated external grille as a certified
protective device; its strength, finger protection, fine-wire exclusion,
airflow restriction and thermal performance are untested. The fan is
uncovered on the enclosure side, so keep internal wiring and fingers away
from its blades, especially with the bezel removed. Secure the fan lead at
the tie point and route it away from the blades. Verify airflow direction
and test driver,
fan and enclosure temperatures under the actual worst-case load; add cooling
or redesign if necessary. The 24 V fan supply is a separate rating from the
24 V motor supply; verify the fan voltage and polarity. Disconnect power
before opening or adjusting the assembly. The enable-switch hole is
mechanical only; select and wire a switch rated for the actual circuit and
intended enable/disconnect function.
