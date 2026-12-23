-- fml_f_devl3.lua
-- Called by Devimon's sideways flight SQ_FLYMV when he runs into a wall: moves him half a unit along his own x axis,
-- lets his next sideways flight begin at the label RIGHT, and puts him into the waiting sequence SQ_WAIT1.
-- fmr_f_devl3.lua is its counterpart, with the label LEFT.
be:sd("MODELCTRL", "f_devl3", 0, "SETLABEL", "SQ_FLYMV/RIGHT")
be:sd("MODELCTRL", "f_devl3", 0, "MOVETRANS", be:MDLgetPosStr(-0.5, 0, 0) .. "/" .. be:MDLgetRotStr(0, 0, 0))
be:sd("MODELCTRL", "f_devl3", 0, "SQ_WAIT1")
