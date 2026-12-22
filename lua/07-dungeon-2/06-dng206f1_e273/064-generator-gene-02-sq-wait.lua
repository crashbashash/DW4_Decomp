-- matt03.lua
-- When a player enters the area, takes enemy group 2 away, living enemies included, and switches laser guns 2 and 3
-- on. The guns go off when nobody is left in the area.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-02")
    be:sd("MODELCTRL", "g_dlasergun", 2, "SETLABEL", "SQ_WAIT/ON")
    be:sd("MODELCTRL", "g_dlasergun", 3, "SETLABEL", "SQ_WAIT/ON")
else
    be:sd("MODELCTRL", "g_dlasergun", 2, "SETLABEL", "SQ_WAIT/OFF")
    be:sd("MODELCTRL", "g_dlasergun", 3, "SETLABEL", "SQ_WAIT/OFF")
end
