-- matg10.lua
-- When a player enters the area, starts enemy group 10 and plays the fire sequence of g_dbush01 object 3, unless flag
-- 124 shows that the group is already finished.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(124) ~= 1 then
        be:sd("MODELCTRL", "g_dbush01", 3, "SQ_FIRE")
        be:sd("GENERATER", nil, -1, "START", "GENE-10")
    end
    be:MATsetRun(0)
end
