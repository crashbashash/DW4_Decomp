-- rl1_f_luce.lua
-- Called by a sequence of Lucemon: moves the helper model f_luce1 to one of six rows or columns of the arena, chosen
-- by the call name (bom1 to bom6), and plays SQ_FRI04 for a row or SQ_FRI03 for a column.
if be:MDLisCallName("bom1") == 1 then
    be:sd("MODELCTRL", "f_luce1", 0, "MOVETRANS", "V<0.0,10.0,30.0>/V<0.0,0.0,0.0>")
    be:sd("MODELCTRL", "f_luce1", 0, "SQ_FRI04")
elseif be:MDLisCallName("bom2") == 1 then
    be:sd("MODELCTRL", "f_luce1", 0, "MOVETRANS", "V<0.0,10.0,0.0>/V<0.0,0,0.0>")
    be:sd("MODELCTRL", "f_luce1", 0, "SQ_FRI04")
elseif be:MDLisCallName("bom3") == 1 then
    be:sd("MODELCTRL", "f_luce1", 0, "MOVETRANS", "V<0.0,10.0,-30.0>/V<0.0,0,0.0>")
    be:sd("MODELCTRL", "f_luce1", 0, "SQ_FRI04")
elseif be:MDLisCallName("bom4") == 1 then
    be:sd("MODELCTRL", "f_luce1", 0, "MOVETRANS", "V<-30.0,10.0,0.0>/V<0.0,0.0,0.0>")
    be:sd("MODELCTRL", "f_luce1", 0, "SQ_FRI03")
elseif be:MDLisCallName("bom5") == 1 then
    be:sd("MODELCTRL", "f_luce1", 0, "MOVETRANS", "V<0.0,10.0,0.0>/V<0.0,0.0,0.0>")
    be:sd("MODELCTRL", "f_luce1", 0, "SQ_FRI03")
elseif be:MDLisCallName("bom6") == 1 then
    be:sd("MODELCTRL", "f_luce1", 0, "MOVETRANS", "V<30.0,10.0,0.0>/V<0.0,0.0,0.0>")
    be:sd("MODELCTRL", "f_luce1", 0, "SQ_FRI03")
end
