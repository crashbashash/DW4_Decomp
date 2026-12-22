-- matt03.lua
-- While a player stands in this area, arrow shooters 1, 2 and 3 are switched on, number 2 slightly later; when nobody
-- is left in it they are switched off. Entering also stops enemy groups 4 and 12 and takes their living enemies away.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-04")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-12")
    be:sd("MODELCTRL", "g_darrowshotter", 1, "SQ_POWERON")
    be:sd("MODELCTRL", "g_darrowshotter", 3, "SQ_POWERON")
    be:sd("MODELCTRL", "g_darrowshotter", 2, "SQ_POWERON", 25)
else
    be:sd("MODELCTRL", "g_darrowshotter", 1, "SQ_POWEROF")
    be:sd("MODELCTRL", "g_darrowshotter", 3, "SQ_POWEROF")
    be:sd("MODELCTRL", "g_darrowshotter", 2, "SQ_POWEROF", 25)
end
