-- matg01.lua
-- When a player enters or leaves the first area, opens door 0 after 30 seconds (once) and starts enemy group 1 while
-- flag 120 is off. Once flags 120 and 121 are set it starts group 3 instead, until flag 122 is set.
if be:MATisPlayer() == 1 then
    if g_door01 ~= 1 then
        be:sd("MODELCTRL", "g_d2door", 0, "SQ_SWON", 1800)
        be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT", 1815)
        g_door01 = 1
    end
    if be:FLGisOn(120) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-01")
    elseif be:FLGisOn(122) ~= 1 then
        if be:FLGisOn(121) == 1 then
            be:sd("GENERATER", nil, -1, "START", "GENE-03")
        end
    else
        be:MATsetRun(0)
    end
end
