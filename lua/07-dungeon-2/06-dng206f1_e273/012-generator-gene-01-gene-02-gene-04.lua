-- matt09.lua
-- When a player enters the area, takes away enemy groups 1, 2, 4, 5, 6, 8 and 10, which still count as to come, and
-- switches fire floor 3 on. When nobody is in the area, the fire floor is switched off.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-01")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-02")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-04")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-05")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-06")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-08")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-10")
    be:sd("MODELCTRL", "g_dfirefloor", 3, "SETLABEL", "SQ_WAIT/ON")
else
    be:sd("MODELCTRL", "g_dfirefloor", 3, "SETLABEL", "SQ_WAIT/OFF")
end
