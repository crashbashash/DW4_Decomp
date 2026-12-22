-- matg09.lua
-- When a player enters the area, starts enemy group 9 and plays the fire sequence of the g_dbush02 object, unless
-- flag 123 shows that the group is already finished.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(123) ~= 1 then
        be:sd("MODELCTRL", "g_dbush02", 0, "SQ_FIRE")
        be:sd("GENERATER", nil, -1, "START", "GENE-09")
    end
    be:MATsetRun(0)
end
