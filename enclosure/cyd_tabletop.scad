// ESP32-2432S028R tabletop enclosure. All dimensions are millimetres.
// Select one part for STL export; "assembly" is for inspection only.
part = "assembly"; // [assembly, layout, switch_fit, screen_fit, shell, bezel, screen_clip, stand]

tilt_angle = 30; // [10:1:55]
power_jack_diameter = 12; // Visual estimate for panel threads; measure before printing.
power_jack_center_y = 67;
power_jack_center_z = 26;
power_jack_body_diameter = 15; // Visual estimate only; measure body and terminals.
power_jack_body_length = 20;
power_jack_terminal_block_length = 12;
power_jack_terminal_block_width = 16;
power_jack_terminal_block_height = 12;
power_jack_terminal_clearance = 6; // Visual keep-out only; verify electrical requirements.
fan_size = 40; // Supplied mechanical drawing: 40.0 +/-0.5 mm.
fan_body_thickness = 10; // Supplied mechanical drawing: 10.0 +/-0.5 mm.
fan_center_y = 42;
fan_center_z = 26;
fan_opening_diameter = 32;
fan_hole_spacing = 32; // Supplied mechanical drawing: 32.0 +/-0.5 mm square.
fan_screw_diameter = 4.5; // Clearance for 3.5 +/-0.2 mm holes and 32.0 +/-0.5 pitch.
fan_guard_rib_width = 1.2;
fan_guard_pitch = 2.69; // Leaves about 1.5 mm between guard ribs.
fan_guard_frame_overlap = 0.6; // Grille overlap into the solid inlet-wall rim.

stand_mount = "insert"; // [insert, pilot]
stand_clearance_diameter = 3.4; // M3 screw clearance in the shell.
stand_insert_diameter = 4.2; // Match the selected M3 heat-set insert.
stand_insert_depth = 5.2;
stand_pilot_diameter = 2.5; // Starting diameter for an M3 x 0.5 tap.
stand_pilot_depth = 7;

board_width = 86;
board_height = 50;
screen_width = 70;
screen_height = 50;
screen_thickness = 3; // Assumed screen thickness in front of the PCB.
screen_edge_clearance = 0.25; // Per side; measure panel and printer fit.
pcb_thickness = 1.6; // Assumed separate PCB thickness behind the screen.
pcb_mount_tape_thickness = 0.2; // Compressed insulating cushion between PCB and clips.
window_width = screen_width+2*screen_edge_clearance;
window_height = screen_height+2*screen_edge_clearance;
window_offset_x = 0;
window_offset_y = 0;
pad_inset_x = 4;
pad_inset_y = 10;

wall = 2.4;
shell_width = 132;
shell_height = 84;
shell_depth = 52;
bezel_thickness = 3;
board_to_bezel_gap = screen_thickness+pcb_thickness-bezel_thickness;
pcb_post_height = board_to_bezel_gap+pcb_mount_tape_thickness;
pcb_post_diameter = 6;
pcb_post_offset = 3.5; // Center outside the PCB edge.
pcb_post_pilot_diameter = 1.6; // Starting pilot for an M2 self-tapping screw.
pcb_post_pilot_depth = 4;
pcb_clip_width = 5;
pcb_clip_thickness = 1.6;
pcb_clip_screw_clearance = 2.4;
pcb_clip_length = pad_inset_x+3.5+pcb_post_offset+pcb_post_diameter/2;
enable_switch_hole_diameter = 6.3; // Supplied panel-hole range: 6 to 6.3 mm.
enable_switch_center_x = 15.5; // Front-view left side; X=0 is the fan/left edge.
enable_switch_center_y = 15;
enable_switch_body_width = 13; // Supplied maximum width; square footprint is assumed.
enable_switch_body_height = 13; // Conservative assumption; measure the other axis.
enable_switch_body_depth = 13; // Conservative supplied body/bushing envelope.
enable_switch_terminal_depth = 5; // Extra provisional terminal and wire space; measure.
enable_switch_clearance = 0.5; // Per side, including behind the terminal envelope.
pilot_diameter = 2.0;
clearance_diameter = 3.2;
stand_base_thickness = 7;
stand_seat_diameter = 10;
stand_seat_height = 2;

// Component proxies: verify board, connector and cable dimensions against hardware.
buck_mount = "holes"; // [holes, tape]
buck_board_length = 45; // Dimensioned LM2596 reference image; hole pattern remains an assumption.
buck_board_width = 23;
buck_board_thickness = 1.6;
buck_component_height = 14;
buck_center_x = 105;
buck_center_y = 38;
buck_hole_spacing_x = 30;
buck_hole_spacing_y = 16;
buck_standoff_height = 4;
buck_screw_pilot_diameter = 2.0; // For measured M2 self-tapping hardware.
buck_screw_pilot_depth = 3.2;
buck_pad_size = 8;

driver_board_length = 42; // Corrected supplied driver board envelope.
driver_board_width = 42;
driver_board_thickness = 1.6;
driver_component_height = 15; // Assumed above the PCB; confirm whether 15 mm includes the PCB.
driver_height_clearance = 2; // Extra vertical margin above the component envelope.
driver_board_tolerance = 1; // Per-side allowance beyond the board outline.
driver_connector_clearance = 5; // Per-side connector keep-out beyond the board.
driver_wire_clearance = 8; // Per-side cable-bend keep-out beyond the board.
driver_clearance_xy = driver_board_tolerance
                      +max(driver_connector_clearance, driver_wire_clearance);
driver_center_x = 40;
driver_center_y = 42;
driver_hole_spacing_x = 34; // Tentative; not dimensioned in supplied board envelope.
driver_hole_spacing_y = 34;
driver_standoff_height = 4;
driver_screw_pilot_diameter = 2.0;
driver_screw_pilot_depth = 3.2;
electronics_min_spacing = 12;
electronics_to_display_clearance = 8;

thermal_baffle_enabled = true;
thermal_baffle_height = 10;
thermal_baffle_thickness = 2;
thermal_baffle_x = 80;
thermal_baffle_y = 30;
thermal_baffle_length = 24;
baffle_wire_notch_width = 8;
baffle_wire_notch_height = 4;
wire_route_width = 5;
wire_route_depth = 1.0; // Leaves at least 1.4 mm of floor.
wire_route_24v_driver = [[110,67], [110,76], [58.5,76], [58.5,42]];
wire_route_24v_buck = [[110,67], [127,62], [127,22], [127.1,22], [127.1,38]];
wire_route_5v_cyd = [[82.5,38], [82.5,20], [24,20], [24,24]];
wire_route_24v_fan = [[14.8,64], [16,74], [26,74], [68,65]];
fan_tie_anchor_x = 16;
fan_tie_anchor_y = 66;
tie_slot_width = 4;
motor_opening_size = 14.5; // Square rear-wall opening; 1.5 mm over 13 mm connector width.
motor_opening_x = 69.75;
motor_opening_y = 42;
motor_bundle_diameter = 5; // Fit-check placeholder only; measure sleeved bundle.
motor_anchor_width = 10;
motor_anchor_length = 8;
motor_anchor_height = 7;
motor_anchor_spacing = 2; // Solid floor between the opening and tie-anchor base.
motor_tie_slot_width = 4;
motor_tie_slot_height = 2.5;
motor_anchor_x = motor_opening_x;
motor_anchor_y = motor_opening_y+motor_opening_size/2
                 +motor_anchor_spacing+motor_anchor_length/2;

boss_y = [5, shell_height - 5];
stand_x = shell_width/2 - 13;
stand_y = [14, shell_height - 14];
stand_hole_diameter = stand_mount == "insert" ? stand_insert_diameter : stand_pilot_diameter;
stand_hole_depth = stand_mount == "insert" ? stand_insert_depth : stand_pilot_depth;
pad_x = board_width/2 - pad_inset_x;
pad_y = board_height/2 - pad_inset_y;
jack_terminal_x = shell_width-wall-power_jack_body_length
                  -power_jack_terminal_block_length/2;

$fn = 64;

function separated_rectangles(x1, y1, w1, h1, x2, y2, w2, h2) =
    abs(x1-x2) >= (w1+w2)/2 || abs(y1-y2) >= (h1+h2)/2;

assert(tilt_angle >= 10 && tilt_angle <= 55, "Tilt must be 10 to 55 degrees.");
assert(shell_width > board_width + 2*wall && shell_height > board_height + 2*wall,
       "Board must fit inside the shell.");
assert(window_width > 0 && window_height > 0 &&
       abs(window_offset_x) + window_width/2 < shell_width/2 - wall &&
       abs(window_offset_y) + window_height/2 < shell_height/2 - wall,
       "Display window must fit inside the bezel.");
assert(screen_width > 0 && screen_height > 0 && screen_thickness > 0 &&
       screen_edge_clearance > 0 && pcb_thickness > 0 &&
       pcb_mount_tape_thickness > 0 && pcb_post_height > 0 &&
       screen_thickness >= bezel_thickness,
       "Screen thickness must reach the bezel underside and leave positive PCB post height.");
assert(pcb_post_offset > pcb_post_diameter/2 &&
       pcb_post_pilot_diameter > 0 &&
       pcb_clip_screw_clearance > pcb_post_pilot_diameter &&
       pcb_clip_width > pcb_clip_screw_clearance &&
       pcb_post_diameter > pcb_clip_screw_clearance &&
       pcb_clip_thickness > 0 && pcb_post_pilot_depth > pcb_post_height &&
       pcb_post_pilot_depth <= bezel_thickness+pcb_post_height-0.8 &&
       pad_inset_x >= 3.5 && pad_inset_x <= board_width/2-3.5 &&
       pad_inset_y >= pcb_clip_width/2 && pad_inset_y <= board_height/2-pcb_clip_width/2,
       "Invalid PCB posts, clip dimensions or blind pilot depth.");
for (x = [-pad_x, pad_x], y = [-pad_y, pad_y])
    assert(separated_rectangles(shell_width/2+x,shell_height/2+y,7,pcb_clip_width,
                                shell_width/2+window_offset_x,
                                shell_height/2-window_offset_y,
                                window_width,window_height),
           "PCB clip contact areas must not enter the screen opening.");
for (sign = [-1, 1], y = [-pad_y, pad_y]) {
    post_x = shell_width/2+sign*(board_width/2+pcb_post_offset);
    clip_x = post_x-sign*(pcb_clip_length/2-pcb_post_diameter/2);
    assert(post_x-pcb_post_diameter/2 > wall &&
           post_x+pcb_post_diameter/2 < shell_width-wall &&
           shell_height/2+y-pcb_post_diameter/2 > wall &&
           shell_height/2+y+pcb_post_diameter/2 < shell_height-wall,
           "PCB post must fit inside the shell.");
    assert(separated_rectangles(clip_x,shell_height/2+y,pcb_clip_length,pcb_clip_width,
                                shell_width/2+window_offset_x,
                                shell_height/2-window_offset_y,
                                window_width,window_height),
           "PCB clip must not cover the screen opening.");
    assert(separated_rectangles(clip_x,shell_height/2+y,pcb_clip_length,pcb_clip_width,
                                enable_switch_center_x,enable_switch_center_y,
                                enable_switch_body_width+2*enable_switch_clearance,
                                enable_switch_body_height+2*enable_switch_clearance),
           "PCB clip overlaps the enable switch keep-out.");
}
assert(enable_switch_hole_diameter > 0 &&
       enable_switch_center_x > enable_switch_hole_diameter/2 &&
       enable_switch_center_x < shell_width-enable_switch_hole_diameter/2 &&
       enable_switch_center_y > enable_switch_hole_diameter/2 &&
       enable_switch_center_y < shell_height-enable_switch_hole_diameter/2,
       "Enable switch hole must fit inside the bezel.");
assert(enable_switch_body_width >= enable_switch_hole_diameter &&
       enable_switch_body_height >= enable_switch_hole_diameter &&
       enable_switch_body_depth > 0 && enable_switch_terminal_depth > 0 &&
       enable_switch_clearance > 0,
       "Invalid enable switch envelope or clearance.");
switch_half_x = enable_switch_body_width/2+enable_switch_clearance;
switch_half_y = enable_switch_body_height/2+enable_switch_clearance;
switch_rear_depth = enable_switch_body_depth+enable_switch_terminal_depth
                    +enable_switch_clearance;
assert(enable_switch_center_x-switch_half_x >= wall &&
       enable_switch_center_x+switch_half_x <= shell_width-wall &&
       enable_switch_center_y-switch_half_y >= wall &&
       enable_switch_center_y+switch_half_y <= shell_height-wall &&
       switch_rear_depth < shell_depth-wall,
       "Enable switch and terminal keep-out must fit inside the shell.");
assert(enable_switch_center_x+switch_half_x <= shell_width/2-board_width/2 ||
       enable_switch_center_x-switch_half_x >= shell_width/2+board_width/2 ||
       enable_switch_center_y+switch_half_y <= shell_height/2-board_height/2 ||
       enable_switch_center_y-switch_half_y >= shell_height/2+board_height/2,
       "Enable switch keep-out overlaps the nominal CYD board outline.");
for (boss_x = [5, shell_width-5], boss_y_value = boss_y)
    assert(sqrt(pow(max(0, abs(enable_switch_center_x-boss_x)-switch_half_x), 2)
                +pow(max(0, abs(enable_switch_center_y-boss_y_value)-switch_half_y), 2))
              >= 4,
           "Enable switch keep-out overlaps a bezel screw boss.");
// Fan Y coordinates are mirrored when the bezel is assembled.
assert(enable_switch_center_x-switch_half_x >= wall+fan_body_thickness ||
       enable_switch_center_x+switch_half_x <= wall ||
       enable_switch_center_y+switch_half_y <= shell_height-fan_center_y-fan_size/2 ||
       enable_switch_center_y-switch_half_y >= shell_height-fan_center_y+fan_size/2 ||
       shell_depth-switch_rear_depth >= fan_center_z+fan_size/2,
       "Enable switch keep-out overlaps the internal fan.");
assert(enable_switch_center_x+enable_switch_hole_diameter/2 <
           shell_width/2+window_offset_x-window_width/2 ||
       enable_switch_center_x-enable_switch_hole_diameter/2 >
           shell_width/2+window_offset_x+window_width/2 ||
       enable_switch_center_y+enable_switch_hole_diameter/2 <
           shell_height/2-window_offset_y-window_height/2 ||
       enable_switch_center_y-enable_switch_hole_diameter/2 >
           shell_height/2-window_offset_y+window_height/2,
       "Enable switch hole must clear the display window.");
assert(enable_switch_center_x+enable_switch_hole_diameter/2 <
           shell_width/2-board_width/2 ||
       enable_switch_center_x-enable_switch_hole_diameter/2 >
           shell_width/2+board_width/2 ||
       enable_switch_center_y+enable_switch_hole_diameter/2 <
           shell_height/2-board_height/2 ||
       enable_switch_center_y-enable_switch_hole_diameter/2 >
           shell_height/2+board_height/2,
       "Enable switch hole must clear the CYD PCB outline.");
for (boss_x = [5, shell_width-5], boss_y_value = boss_y)
    assert(sqrt((enable_switch_center_x-boss_x)*(enable_switch_center_x-boss_x)
                +(enable_switch_center_y-boss_y_value)
                  *(enable_switch_center_y-boss_y_value))
              > (enable_switch_hole_diameter+clearance_diameter)/2,
           "Enable switch hole must clear bezel fastener holes.");
assert(board_to_bezel_gap > 0 && board_to_bezel_gap < shell_depth - wall,
       "PCB support posts must fit inside the shell.");
assert(power_jack_diameter > 0 && power_jack_diameter < shell_depth - 2*wall,
       "Power jack hole is too large for the side wall.");
assert(fan_hole_spacing + fan_screw_diameter < shell_depth - 2*wall &&
       fan_opening_diameter < shell_depth - 2*wall &&
       fan_size < min(shell_height-2*wall, shell_depth-2*wall),
       "Fan body or pattern does not fit on the side wall.");
assert(fan_center_y-fan_size/2 > 0 && fan_center_y+fan_size/2 < shell_height &&
       fan_center_z-fan_size/2 > 0 && fan_center_z+fan_size/2 < shell_depth,
       "Fan body must fit within the left side wall.");
assert(power_jack_diameter > 0 && power_jack_center_y > wall &&
       power_jack_center_y < shell_height-wall &&
       power_jack_center_z > wall && power_jack_center_z < shell_depth-wall,
       "Power jack hole must be inside the side wall.");
assert(power_jack_center_y-power_jack_diameter/2 > wall &&
       power_jack_center_y+power_jack_diameter/2 < shell_height-wall &&
       power_jack_center_z-power_jack_diameter/2 > wall &&
       power_jack_center_z+power_jack_diameter/2 < shell_depth-wall,
       "Power jack hole diameter must fit within the side wall.");
assert(power_jack_body_diameter >= power_jack_diameter &&
       power_jack_body_length > 0 && power_jack_body_length < shell_width-2*wall &&
       power_jack_terminal_block_length > 0 && power_jack_terminal_block_width > 0 &&
       power_jack_terminal_block_height > 0 && power_jack_terminal_clearance >= 0,
       "Invalid barrel jack body envelope.");
assert(power_jack_center_y-(power_jack_terminal_block_width/2
                             +power_jack_terminal_clearance) >= wall &&
       power_jack_center_y+(power_jack_terminal_block_width/2
                             +power_jack_terminal_clearance) <= shell_height-wall &&
       power_jack_center_z-(power_jack_terminal_block_height/2
                             +power_jack_terminal_clearance) >= wall &&
       power_jack_center_z+(power_jack_terminal_block_height/2
                             +power_jack_terminal_clearance) <= shell_depth-wall &&
       jack_terminal_x-(power_jack_terminal_block_length/2
                        +power_jack_terminal_clearance) >= wall &&
       jack_terminal_x+(power_jack_terminal_block_length/2
                        +power_jack_terminal_clearance) <= shell_width-wall,
       "Jack terminal block and visual clearance must fit inside the shell.");
assert(fan_hole_spacing + fan_screw_diameter < fan_size &&
       fan_opening_diameter < fan_size,
       "Fan opening and mounting holes must fit inside the fan frame.");
assert(fan_size > 0 && fan_body_thickness > 0 && fan_screw_diameter > 0,
       "Fan envelope dimensions must be positive.");
assert(fan_guard_rib_width > 0 &&
       fan_guard_pitch > fan_guard_rib_width &&
       fan_guard_pitch <= fan_guard_rib_width+1.501 &&
       fan_guard_frame_overlap > 0 &&
       fan_opening_diameter+2*fan_guard_frame_overlap <= fan_size &&
       fan_center_y-fan_opening_diameter/2-fan_guard_frame_overlap >= 0 &&
       fan_center_y+fan_opening_diameter/2+fan_guard_frame_overlap <= shell_height &&
       fan_center_z-fan_opening_diameter/2-fan_guard_frame_overlap >= 0 &&
       fan_center_z+fan_opening_diameter/2+fan_guard_frame_overlap <= shell_depth,
       "External grille must fit the inlet; guard ribs must leave no more than 1.5 mm openings.");
assert(stand_mount == "insert" || stand_mount == "pilot", "Select insert or pilot.");
assert(motor_opening_size >= 14 && motor_bundle_diameter > 0 &&
       motor_bundle_diameter < motor_opening_size &&
       motor_anchor_spacing >= 2 && motor_anchor_width >= motor_bundle_diameter+2 &&
       motor_anchor_length > motor_tie_slot_width+2 &&
       motor_tie_slot_width > 0 && motor_tie_slot_height > 0 &&
       motor_anchor_height >= 2+motor_tie_slot_height+2,
       "Invalid motor entry, sleeved-bundle or tie-anchor dimensions.");
for (entry = [[motor_opening_x, motor_opening_y, motor_opening_size, motor_opening_size],
              [motor_anchor_x, motor_anchor_y, motor_anchor_width, motor_anchor_length]]) {
    assert(entry[0]-entry[2]/2 > wall && entry[0]+entry[2]/2 < shell_width-wall &&
           entry[1]-entry[3]/2 > wall && entry[1]+entry[3]/2 < shell_height-wall,
           "Motor entry and anchor must fit on the rear shell floor.");
    assert(separated_rectangles(entry[0],entry[1],entry[2],entry[3],
                                driver_center_x,driver_center_y,
                                driver_board_length,driver_board_width) &&
           separated_rectangles(entry[0],entry[1],entry[2],entry[3],
                                buck_center_x,buck_center_y,
                                buck_board_length,buck_board_width),
           "Motor entry or anchor overlaps a nominal component board.");
    assert(separated_rectangles(entry[0],entry[1],entry[2],entry[3],
                                wall+fan_body_thickness/2,fan_center_y,
                                fan_body_thickness,fan_size) &&
           separated_rectangles(entry[0],entry[1],entry[2],entry[3],
                                jack_terminal_x,power_jack_center_y,
                                power_jack_terminal_block_length+2*power_jack_terminal_clearance,
                                power_jack_terminal_block_width+2*power_jack_terminal_clearance),
           "Motor entry or anchor overlaps the fan or jack terminal keep-out.");
    assert(!thermal_baffle_enabled ||
           separated_rectangles(entry[0],entry[1],entry[2],entry[3],
                                thermal_baffle_x,thermal_baffle_y+thermal_baffle_length/2,
                                thermal_baffle_thickness,thermal_baffle_length),
           "Motor entry or anchor overlaps the thermal baffle.");
    for (x = [shell_width/2-stand_x, shell_width/2+stand_x], y = stand_y)
        assert(separated_rectangles(entry[0],entry[1],entry[2],entry[3],
                                    x,y,stand_seat_diameter,stand_seat_diameter),
               "Motor entry or anchor overlaps a stand screw seat.");
}
for (x = [shell_width/2-stand_x, shell_width/2+stand_x])
    assert(separated_rectangles(motor_opening_x,motor_opening_y,motor_opening_size,motor_opening_size,
                                x,shell_height/2,12,shell_height),
           "Motor opening overlaps a stand rib.");
assert(motor_opening_y-motor_opening_size/2 > 8/cos(tilt_angle) &&
       motor_opening_y+motor_opening_size/2 < shell_height-8/cos(tilt_angle),
       "Motor opening overlaps a stand crossbar.");
assert(stand_clearance_diameter > 3 && stand_clearance_diameter < stand_seat_diameter &&
       stand_hole_diameter > 0 && stand_hole_diameter <= 8 && stand_hole_depth > 0,
       "Invalid stand mounting hole dimensions.");
assert(stand_base_thickness + (stand_y[0]-stand_hole_diameter/2)*sin(tilt_angle)
       - stand_hole_depth*cos(tilt_angle) > 0.8,
       "Stand mounting holes would break through the tabletop face.");
assert((shell_height-stand_y[1]-stand_hole_diameter/2)*cos(tilt_angle)
       - stand_hole_depth*sin(tilt_angle) > 0.8,
       "Stand mounting holes would break through the rear end.");
assert(buck_mount == "holes" || buck_mount == "tape", "Select buck holes or tape.");
assert(buck_board_length > buck_hole_spacing_x &&
       buck_board_width > buck_hole_spacing_y &&
       buck_hole_spacing_x > 0 && buck_hole_spacing_y > 0 &&
       driver_board_length > driver_hole_spacing_x &&
       driver_board_width > driver_hole_spacing_y &&
       buck_screw_pilot_depth < buck_standoff_height &&
       driver_screw_pilot_depth < driver_standoff_height,
       "Invalid component mounting dimensions.");
assert(buck_center_x-buck_board_length/2 > wall &&
       buck_center_x+buck_board_length/2 < shell_width-wall &&
       buck_center_y-buck_board_width/2 > wall &&
       buck_center_y+buck_board_width/2 < shell_height-wall &&
       driver_center_x-driver_board_length/2 > wall &&
       driver_center_x+driver_board_length/2 < shell_width-wall &&
       driver_center_y-driver_board_width/2 > wall &&
       driver_center_y+driver_board_width/2 < shell_height-wall &&
       driver_center_x-driver_board_length/2-driver_clearance_xy >= wall &&
       driver_center_x+driver_board_length/2+driver_clearance_xy <= shell_width-wall &&
       driver_center_y-driver_board_width/2-driver_clearance_xy >= wall &&
       driver_center_y+driver_board_width/2+driver_clearance_xy <= shell_height-wall,
       "Component board envelopes must fit on the interior floor.");
assert(sqrt(pow(max(0, abs(buck_center_x-driver_center_x)
                        -(buck_board_length+driver_board_length)/2
                        -driver_clearance_xy), 2)
            + pow(max(0, abs(buck_center_y-driver_center_y)
                        -(buck_board_width+driver_board_width)/2
                        -driver_clearance_xy), 2))
       >= electronics_min_spacing,
       "Buck and driver envelopes need more separation.");
jack_buck_dx = max(0, abs(jack_terminal_x-buck_center_x)
                      -(power_jack_terminal_block_length
                        +2*power_jack_terminal_clearance+buck_board_length)/2);
jack_buck_dy = max(0, abs(power_jack_center_y-buck_center_y)
                      -(power_jack_terminal_block_width
                        +2*power_jack_terminal_clearance+buck_board_width)/2);
jack_driver_dx = max(0, abs(jack_terminal_x-driver_center_x)
                        -(power_jack_terminal_block_length
                          +2*power_jack_terminal_clearance+driver_board_length)/2
                          -driver_clearance_xy);
jack_driver_dy = max(0, abs(power_jack_center_y-driver_center_y)
                        -(power_jack_terminal_block_width
                          +2*power_jack_terminal_clearance+driver_board_width)/2
                          -driver_clearance_xy);
assert(jack_buck_dx > 0 || jack_buck_dy > 0,
       "Jack terminal keep-out overlaps the buck board envelope.");
assert(jack_driver_dx > 0 || jack_driver_dy > 0,
       "Jack terminal keep-out overlaps the driver board envelope.");
assert(!thermal_baffle_enabled ||
       (thermal_baffle_x-thermal_baffle_thickness/2 >
            driver_center_x+driver_board_length/2+driver_clearance_xy &&
        thermal_baffle_x+thermal_baffle_thickness/2 <
            buck_center_x-buck_board_length/2 &&
        thermal_baffle_y >= wall &&
        thermal_baffle_y+thermal_baffle_length <= shell_height-wall &&
        baffle_wire_notch_height < thermal_baffle_height),
       "Thermal baffle must fit between the component zones.");
assert(shell_depth-bezel_thickness-board_to_bezel_gap-wall >
       max(buck_standoff_height+buck_board_thickness+buck_component_height,
           driver_standoff_height+driver_board_thickness+driver_component_height
               +driver_height_clearance)
           + electronics_to_display_clearance,
       "Increase shell depth or reduce component height to clear the display PCB.");
assert(wire_route_depth > 0 && wire_route_depth < wall-0.2 &&
       wire_route_width >= 2 && baffle_wire_notch_height > 0 &&
       driver_board_tolerance >= 0 && driver_connector_clearance >= 0 &&
       driver_wire_clearance >= 0 && driver_height_clearance >= 0,
       "Cable guides must leave a continuous shell floor.");
assert(len(wire_route_24v_driver) >= 2 && len(wire_route_24v_buck) >= 2 &&
       len(wire_route_5v_cyd) >= 2 && len(wire_route_24v_fan) >= 2,
       "Each cable guide needs at least two XY points.");
for (p = concat(concat(concat(wire_route_24v_driver, wire_route_24v_buck),
                       wire_route_5v_cyd), wire_route_24v_fan))
    assert(p[0] >= wall+wire_route_width/2 &&
           p[0] <= shell_width-wall-wire_route_width/2 &&
           p[1] >= wall+wire_route_width/2 &&
           p[1] <= shell_height-wall-wire_route_width/2,
           "Cable guide points must remain on the interior floor.");

module x_hole(x, y, z, diameter, length) {
    translate([x, y, z]) rotate([0, 90, 0])
        cylinder(d=diameter, h=length, center=true);
}

module floor_wire_route(path) {
    for (i = [0:len(path)-2])
        hull() {
            translate([path[i][0], path[i][1], wall-wire_route_depth])
                cylinder(d=wire_route_width, h=wire_route_depth+0.2);
            translate([path[i+1][0], path[i+1][1], wall-wire_route_depth])
                cylinder(d=wire_route_width, h=wire_route_depth+0.2);
        }
}

module mount_post(x, y, height, hole_diameter, hole_depth) {
    difference() {
        translate([x, y, wall]) cylinder(d=6, h=height);
        translate([x, y, wall+height-hole_depth])
            cylinder(d=hole_diameter, h=hole_depth+0.1);
    }
}

module component_mounts() {
    if (buck_mount == "holes") {
        for (x = [-buck_hole_spacing_x/2, buck_hole_spacing_x/2],
             y = [-buck_hole_spacing_y/2, buck_hole_spacing_y/2])
            mount_post(buck_center_x+x, buck_center_y+y, buck_standoff_height,
                       buck_screw_pilot_diameter, buck_screw_pilot_depth);
    } else {
        for (x = [-buck_board_length/2+buck_pad_size/2,
                   buck_board_length/2-buck_pad_size/2],
             y = [-buck_board_width/2+buck_pad_size/2,
                   buck_board_width/2-buck_pad_size/2])
            translate([buck_center_x+x-buck_pad_size/2,
                       buck_center_y+y-buck_pad_size/2, wall])
                cube([buck_pad_size, buck_pad_size, 2]);
    }
    for (x = [-driver_hole_spacing_x/2, driver_hole_spacing_x/2],
         y = [-driver_hole_spacing_y/2, driver_hole_spacing_y/2])
        mount_post(driver_center_x+x, driver_center_y+y, driver_standoff_height,
                   driver_screw_pilot_diameter, driver_screw_pilot_depth);
}

module fan_guard_grid(diameter, thickness) {
    rib_count = floor((diameter/2-fan_guard_rib_width/2)/fan_guard_pitch);
    rib_span = diameter + 2*fan_guard_rib_width;
    intersection() {
        union() {
            for (i = [-rib_count:rib_count]) {
                translate([i*fan_guard_pitch-fan_guard_rib_width/2,
                           -rib_span/2, 0])
                    cube([fan_guard_rib_width, rib_span, thickness]);
                translate([-rib_span/2,
                           i*fan_guard_pitch-fan_guard_rib_width/2, 0])
                    cube([rib_span, fan_guard_rib_width, thickness]);
            }
        }
        cylinder(d=diameter, h=thickness);
    }
}

module fan_guard_integral() {
    // Span from just outside the shell through the wall for a robust union.
    translate([-0.1, fan_center_y, fan_center_z])
        rotate([90, 0, 90])
            fan_guard_grid(fan_opening_diameter+2*fan_guard_frame_overlap,
                           wall+0.2);
}

module shell() {
    union() {
        difference() {
            union() {
                difference() {
                    cube([shell_width, shell_height, shell_depth], center=false);
                    translate([wall, wall, wall])
                        cube([shell_width-2*wall, shell_height-2*wall, shell_depth]);
                }
                // Bezel screw bosses are connected to both adjacent walls.
                for (x = [5, shell_width-5], y = boss_y)
                    translate([x, y, wall]) cylinder(d=8, h=shell_depth-wall);
                // Flat internal washer seats around the stand clearance holes.
                for (x = [shell_width/2-stand_x, shell_width/2+stand_x], y = stand_y)
                    translate([x, y, wall])
                        cylinder(d=stand_seat_diameter, h=stand_seat_height);
                component_mounts();
                if (thermal_baffle_enabled)
                    translate([thermal_baffle_x-thermal_baffle_thickness/2,
                               thermal_baffle_y, wall])
                        cube([thermal_baffle_thickness, thermal_baffle_length,
                              thermal_baffle_height]);
                // Internal tie anchor: the tunnel accepts a small cable tie.
                translate([shell_width-16, shell_height-31, wall])
                    cube([10, 8, 7]);
                // Separate tie point keeps the fan lead near its side entry.
                translate([fan_tie_anchor_x, fan_tie_anchor_y, wall])
                    cube([10, 8, 7]);
                translate([motor_anchor_x-motor_anchor_width/2,
                           motor_anchor_y-motor_anchor_length/2, wall])
                    cube([motor_anchor_width, motor_anchor_length, motor_anchor_height]);
            }
            for (x = [5, shell_width-5], y = boss_y)
                translate([x, y, shell_depth-10])
                    cylinder(d=pilot_diameter, h=10.1);
            for (x = [shell_width/2-stand_x, shell_width/2+stand_x], y = stand_y)
                translate([x, y, -0.1])
                    cylinder(d=stand_clearance_diameter,
                             h=wall+stand_seat_height+0.2);
            translate([motor_opening_x-motor_opening_size/2,
                       motor_opening_y-motor_opening_size/2, -0.1])
                cube([motor_opening_size, motor_opening_size, wall+0.2]);
            // Left side: fan airflow and four mounting holes.
            x_hole(wall/2, fan_center_y, fan_center_z,
                   fan_opening_diameter, wall+0.2);
            for (y = [-fan_hole_spacing/2, fan_hole_spacing/2],
                 z = [-fan_hole_spacing/2, fan_hole_spacing/2])
                x_hole(wall/2, fan_center_y+y, fan_center_z+z,
                       fan_screw_diameter, wall+0.2);
            // Right side: outlets downstream of the fan and the barrel jack.
            for (y = [12:8:44], z = [10, 18, 26, 34])
                x_hole(shell_width-wall/2, y, z, 3.5, wall+0.2);
            x_hole(shell_width-wall/2, power_jack_center_y, power_jack_center_z,
                   power_jack_diameter, wall+0.2);
            floor_wire_route(wire_route_24v_driver);
            floor_wire_route(wire_route_24v_buck);
            floor_wire_route(wire_route_5v_cyd);
            floor_wire_route(wire_route_24v_fan);
            if (thermal_baffle_enabled)
                translate([thermal_baffle_x-thermal_baffle_thickness/2-0.1,
                           shell_height/2-baffle_wire_notch_width/2, wall-0.1])
                    cube([thermal_baffle_thickness+0.2, baffle_wire_notch_width,
                          baffle_wire_notch_height+0.1]);
            translate([shell_width-17, shell_height-29, wall+2])
                cube([12, tie_slot_width, 2.5]);
            translate([fan_tie_anchor_x-1, fan_tie_anchor_y+2, wall+2])
                cube([12, tie_slot_width, 2.5]);
            translate([motor_anchor_x-motor_anchor_width/2-0.1,
                       motor_anchor_y-motor_tie_slot_width/2, wall+2])
                cube([motor_anchor_width+0.2, motor_tie_slot_width,
                      motor_tie_slot_height]);
        }
        fan_guard_integral();
    }
}

module bezel() {
    // Export face down, with the PCB clip posts projecting upward.
    difference() {
        union() {
            cube([shell_width, shell_height, bezel_thickness]);
            for (sign = [-1, 1], y = [-pad_y, pad_y])
                translate([shell_width/2+sign*(board_width/2+pcb_post_offset),
                           shell_height/2+y, bezel_thickness])
                    cylinder(d=pcb_post_diameter, h=pcb_post_height);
        }
        translate([shell_width/2+window_offset_x-window_width/2,
                   shell_height/2-window_offset_y-window_height/2, -0.1])
            cube([window_width, window_height, bezel_thickness+0.2]);
        for (x = [5, shell_width-5], y = boss_y)
            translate([x, y, -0.1]) cylinder(d=clearance_diameter, h=bezel_thickness+0.2);
        translate([enable_switch_center_x, enable_switch_center_y, -0.1])
            cylinder(d=enable_switch_hole_diameter, h=bezel_thickness+0.2);
        for (sign = [-1, 1], y = [-pad_y, pad_y])
            translate([shell_width/2+sign*(board_width/2+pcb_post_offset),
                       shell_height/2+y,
                       bezel_thickness+pcb_post_height-pcb_post_pilot_depth])
                cylinder(d=pcb_post_pilot_diameter, h=pcb_post_pilot_depth+0.1);
    }
}

module screen_clip() {
    difference() {
        cube([pcb_clip_length, pcb_clip_width, pcb_clip_thickness]);
        translate([pcb_post_diameter/2, pcb_clip_width/2, -0.1])
            cylinder(d=pcb_clip_screw_clearance, h=pcb_clip_thickness+0.2);
    }
}

module screen_clips_preview() {
    for (sign = [-1, 1], y = [-pad_y, pad_y])
        translate([shell_width/2+sign*(board_width/2+pcb_post_offset),
                   shell_height/2+y,
                   bezel_thickness+pcb_post_height])
            rotate([0, 0, sign == -1 ? 0 : 180])
                translate([-pcb_post_diameter/2, -pcb_clip_width/2, 0])
                    screen_clip();
}

// Side-profile ribs fill the space between the tilted shell and tabletop.
module stand_rib(x0, width) {
    length = shell_height*cos(tilt_angle);
    back_height = stand_base_thickness + shell_height*sin(tilt_angle);
    translate([x0, 0, 0])
        polyhedron(
            points=[[0,0,0], [width,0,0], [width,length,0], [0,length,0],
                    [0,0,stand_base_thickness], [width,0,stand_base_thickness],
                    [width,length,back_height], [0,length,back_height]],
            faces=[[1,2,3,0], [7,6,5,4], [4,5,1,0],
                   [5,6,2,1], [6,7,3,2], [7,4,0,3]]);
}

module stand() {
    difference() {
        union() {
            for (x = [shell_width/2-stand_x-6, shell_width/2+stand_x-6])
                stand_rib(x, 12);
            // Low crossbars keep the two ribs connected without closing the underside.
            for (y = [0, shell_height*cos(tilt_angle)-8])
                translate([shell_width/2-stand_x-6, y, 0])
                    cube([2*stand_x+12, 8, stand_base_thickness]);
        }
        translate([0, 0, stand_base_thickness]) rotate([tilt_angle, 0, 0])
            for (x = [shell_width/2-stand_x, shell_width/2+stand_x], y = stand_y)
                translate([x, y, -stand_hole_depth])
                    cylinder(d=stand_hole_diameter, h=stand_hole_depth+0.1);
    }
}

module fan_preview() {
    difference() {
        translate([wall+fan_body_thickness/2, fan_center_y, fan_center_z])
            cube([fan_body_thickness, fan_size, fan_size], center=true);
        x_hole(wall+fan_body_thickness/2, fan_center_y, fan_center_z,
               fan_opening_diameter, fan_body_thickness+0.2);
        for (y = [-fan_hole_spacing/2, fan_hole_spacing/2],
             z = [-fan_hole_spacing/2, fan_hole_spacing/2])
            x_hole(wall+fan_body_thickness/2, fan_center_y+y, fan_center_z+z,
                   fan_screw_diameter, fan_body_thickness+0.2);
    }
}

module power_jack_preview() {
    union() {
        translate([shell_width-wall-power_jack_body_length/2,
                   power_jack_center_y, power_jack_center_z])
            rotate([0, -90, 0])
                cylinder(d=power_jack_body_diameter,
                         h=power_jack_body_length, center=true);
        translate([shell_width-wall-power_jack_body_length
                       -power_jack_terminal_block_length/2,
                   power_jack_center_y, power_jack_center_z])
            cube([power_jack_terminal_block_length,
                  power_jack_terminal_block_width,
                  power_jack_terminal_block_height], center=true);
    }
}

module power_jack_clearance_preview() {
    translate([shell_width-wall-power_jack_body_length
                   -power_jack_terminal_block_length/2,
               power_jack_center_y, power_jack_center_z])
        cube([power_jack_terminal_block_length+2*power_jack_terminal_clearance,
              power_jack_terminal_block_width+2*power_jack_terminal_clearance,
              power_jack_terminal_block_height+2*power_jack_terminal_clearance],
             center=true);
}

module enable_switch_preview() {
    translate([enable_switch_center_x, enable_switch_center_y, bezel_thickness]) {
        color([0.75, 0.25, 0.1, 0.75])
            translate([-enable_switch_body_width/2, -enable_switch_body_height/2, 0])
                cube([enable_switch_body_width, enable_switch_body_height,
                      enable_switch_body_depth]);
        color([0.95, 0.4, 0.1, 0.18])
            translate([-switch_half_x, -switch_half_y, 0])
                cube([2*switch_half_x, 2*switch_half_y, switch_rear_depth]);
    }
}

module screen_preview() {
    color([0.06, 0.12, 0.18, 0.8])
        translate([shell_width/2+window_offset_x-screen_width/2,
                   shell_height/2-window_offset_y-screen_height/2, 0])
            cube([screen_width, screen_height, screen_thickness]);
    color([0.1, 0.5, 0.8, 0.35])
        translate([shell_width/2-board_width/2, shell_height/2-board_height/2,
                   screen_thickness])
            cube([board_width, board_height, pcb_thickness]);
}

module board_preview(x, y, length, width, thickness, component_height, standoff_height) {
    translate([x, y, wall + standoff_height + thickness/2])
        cube([length, width, thickness], center=true);
    translate([x, y, wall + standoff_height + thickness + component_height/2])
        cube([length*0.68, width*0.72, component_height], center=true);
}

module component_proxies() {
    color([0.15, 0.17, 0.2, 0.9])
        board_preview(driver_center_x, driver_center_y, driver_board_length,
                      driver_board_width, driver_board_thickness, driver_component_height,
                      driver_standoff_height);
    color([0.15, 0.4, 0.78, 0.9])
        board_preview(buck_center_x, buck_center_y, buck_board_length,
                      buck_board_width, buck_board_thickness, buck_component_height,
                      buck_standoff_height);
    color([0.08, 0.08, 0.08, 0.9]) fan_preview();
    color([0.9, 0.2, 0.12, 0.12]) power_jack_clearance_preview();
    color([0.7, 0.7, 0.73, 1]) power_jack_preview();
}

module layout() {
    color([0.25, 0.42, 0.62, 0.18]) shell();
    component_proxies();
}

module switch_fit() {
    color([0.72, 0.76, 0.82, 0.4]) bezel();
    enable_switch_preview();
    screen_preview();
    color([0.1, 0.1, 0.1, 0.2])
        translate([wall, shell_height-fan_center_y-fan_size/2,
                   shell_depth+bezel_thickness-fan_center_z-fan_size/2])
            cube([fan_body_thickness, fan_size, fan_size]);
}

module screen_fit() {
    color([0.72, 0.76, 0.82, 0.45]) bezel();
    screen_preview();
    color([0.85, 0.55, 0.1, 0.9]) screen_clips_preview();
}

module assembly() {
    color("dimgray") stand();
    translate([0, 0, stand_base_thickness]) rotate([tilt_angle, 0, 0]) {
        layout();
        // The printed bezel is flipped to put the display pads inside the shell.
        translate([0, shell_height, shell_depth+bezel_thickness])
            rotate([180, 0, 0]) {
                color([0.72, 0.76, 0.82, 0.12]) bezel();
                enable_switch_preview();
                screen_preview();
                color([0.85, 0.55, 0.1, 0.9]) screen_clips_preview();
            }
    }
}

if (part == "shell") shell();
else if (part == "bezel") bezel();
else if (part == "screen_clip") screen_clip();
else if (part == "stand")
    // Put the side of one rib flat on the print bed.
    translate([0, 0, shell_width/2+stand_x+6])
        rotate([0, 90, 0]) stand();
else if (part == "layout") layout();
else if (part == "switch_fit") switch_fit();
else if (part == "screen_fit") screen_fit();
else if (part == "assembly") assembly();
else assert(false, "Unknown part selection.");
