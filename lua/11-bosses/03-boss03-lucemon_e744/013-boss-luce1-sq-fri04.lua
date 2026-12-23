-- rl1_f_luce.lua
-- Called by Lucemon's sequences SQ_LAND1 to SQ_LAND6 and, with bom5, by his entry sequences: moves the helper model
-- f_luce1 to one of three rows or columns of the arena and plays SQ_FRI04 for a row, SQ_FRI03 for a column. It marks
-- the line where gr1_f_luce.lua sets off five explosions. The lines lie 30 apart, twice as far as in gl1_f_luce.lua.

-- bom1 to bom3: the three rows, at z 30, 0 and -30.
if be:MDLisCallName("bom1") == 1 then
    be:sd("MODELCTRL", "f_luce1", 0, "MOVETRANS", "V<0.0,10.0,30.0>/V<0.0,0.0,0.0>")
    be:sd("MODELCTRL", "f_luce1", 0, "SQ_FRI04")
elseif be:MDLisCallName("bom2") == 1 then
    be:sd("MODELCTRL", "f_luce1", 0, "MOVETRANS", "V<0.0,10.0,0.0>/V<0.0,0,0.0>")
    be:sd("MODELCTRL", "f_luce1", 0, "SQ_FRI04")
elseif be:MDLisCallName("bom3") == 1 then
    be:sd("MODELCTRL", "f_luce1", 0, "MOVETRANS", "V<0.0,10.0,-30.0>/V<0.0,0,0.0>")
    be:sd("MODELCTRL", "f_luce1", 0, "SQ_FRI04")
-- bom4 to bom6: the three columns, at x -30, 0 and 30.
elseif be:MDLisCallName("bom4") == 1 then
    be:sd("MODELCTRL", "f_luce1", 0, "MOVETRANS", "V<-30.0,10.0,0.0>/V<0.0,0.0,0.0>")
    be:sd("MODELCTRL", "f_luce1", 0, "SQ_FRI03")
-- The middle column; also used by SQ_ENTR and by SQ_ENTY01 and SQ_ENTY02, which begin his second and third phase.
elseif be:MDLisCallName("bom5") == 1 then
    be:sd("MODELCTRL", "f_luce1", 0, "MOVETRANS", "V<0.0,10.0,0.0>/V<0.0,0.0,0.0>")
    be:sd("MODELCTRL", "f_luce1", 0, "SQ_FRI03")
elseif be:MDLisCallName("bom6") == 1 then
    be:sd("MODELCTRL", "f_luce1", 0, "MOVETRANS", "V<30.0,10.0,0.0>/V<0.0,0.0,0.0>")
    be:sd("MODELCTRL", "f_luce1", 0, "SQ_FRI03")
end
