-- matt05.lua
-- When a player enters the area, takes enemy groups 1, 6, 7 and 9 away, living enemies included, and switches fire
-- floor 2 on. The fire floor goes off when nobody is left in the area.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-01")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-06")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-07")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-09")
    be:sd("MODELCTRL", "g_dfirefloor", 2, "SETLABEL", "SQ_WAIT/ON")
else
    be:sd("MODELCTRL", "g_dfirefloor", 2, "SETLABEL", "SQ_WAIT/OFF")
end
