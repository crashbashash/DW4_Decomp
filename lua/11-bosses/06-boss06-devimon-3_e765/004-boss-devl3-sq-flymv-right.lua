-- fml_f_devl3.lua
-- Called by a sequence of Devimon's model: moves him a small step to one side, sets the label of his flying movement
-- to RIGHT and returns him to a waiting sequence.
be:sd("MODELCTRL", "f_devl3", 0, "SETLABEL", "SQ_FLYMV/RIGHT")
be:sd("MODELCTRL", "f_devl3", 0, "MOVETRANS", be:MDLgetPosStr(-0.5, 0, 0) .. "/" .. be:MDLgetRotStr(0, 0, 0))
be:sd("MODELCTRL", "f_devl3", 0, "SQ_WAIT1")
