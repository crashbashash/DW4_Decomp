-- gl1_f_luce.lua
-- Called by Lucemon's sequences SQ_BOMB1 to SQ_BOMB6: moves the helper model f_luce1 to one of three rows (bom1 to
-- bom3) or three columns (bom4 to bom6) of the arena and plays SQ_FRI02 for a row, SQ_FRI01 for a column. The lines
-- lie 15 apart, half as far as in rl1_f_luce.lua; why is not known. Whether the two sequences show a warning or an
-- attack is not known, nor what f_luce1 looks like.

-- bom1 to bom3: the three rows, at z 15, 0 and -15.
if be:MDLisCallName("bom1") == 1 then
    be:sd("MODELCTRL", "f_luce1", 0, "MOVETRANS", "V<0.0,10.0,15.0>/V<0.0,0.0,0.0>")
    be:sd("MODELCTRL", "f_luce1", 0, "SQ_FRI02")
elseif be:MDLisCallName("bom2") == 1 then
    be:sd("MODELCTRL", "f_luce1", 0, "MOVETRANS", "V<0.0,10.0,0.0>/V<0.0,0,0.0>")
    be:sd("MODELCTRL", "f_luce1", 0, "SQ_FRI02")
elseif be:MDLisCallName("bom3") == 1 then
    be:sd("MODELCTRL", "f_luce1", 0, "MOVETRANS", "V<0.0,10.0,-15.0>/V<0.0,0,0.0>")
    be:sd("MODELCTRL", "f_luce1", 0, "SQ_FRI02")
-- bom4 to bom6: the three columns, at x -15, 0 and 15.
elseif be:MDLisCallName("bom4") == 1 then
    be:sd("MODELCTRL", "f_luce1", 0, "MOVETRANS", "V<-15.0,10.0,0.0>/V<0.0,0.0,0.0>")
    be:sd("MODELCTRL", "f_luce1", 0, "SQ_FRI01")
elseif be:MDLisCallName("bom5") == 1 then
    be:sd("MODELCTRL", "f_luce1", 0, "MOVETRANS", "V<0.0,10.0,0.0>/V<0.0,0.0,0.0>")
    be:sd("MODELCTRL", "f_luce1", 0, "SQ_FRI01")
elseif be:MDLisCallName("bom6") == 1 then
    be:sd("MODELCTRL", "f_luce1", 0, "MOVETRANS", "V<15.0,10.0,0.0>/V<0.0,0.0,0.0>")
    be:sd("MODELCTRL", "f_luce1", 0, "SQ_FRI01")
end
