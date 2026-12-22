-- matt04.lua
-- When a player enters the area, takes away enemy groups 3, 4, 5, 7, 9 and 10, which still count as to come, and
-- switches fire floor 1 on. When nobody is in the area, the fire floor is switched off.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-03")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-04")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-05")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-07")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-09")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-10")
    be:sd("MODELCTRL", "g_dfirefloor", 1, "SETLABEL", "SQ_WAIT/ON")
else
    be:sd("MODELCTRL", "g_dfirefloor", 1, "SETLABEL", "SQ_WAIT/OFF")
end
