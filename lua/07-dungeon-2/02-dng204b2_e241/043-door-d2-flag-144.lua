-- gene17.lua
-- When enemy group 17 is finished, restarts it as long as dark tower 1 stands (flag 170 off). Once the tower is
-- destroyed, sets flag 144 and opens door 6 if groups 8, 18 and 19 are finished too.
if be:FLGisOn(170) ~= 1 then
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-17", 1)
else
    be:FLGset(144, 1)
    if be:FLGisOn(135) + be:FLGisOn(145) + be:FLGisOn(146) == 3 then
        be:sd("MODELCTRL", "g_d2door", 6, "SQ_SWON", 30)
        be:sd("HITLANDMODEL", "doorwall07", 0, "OFFHIT", 45)
    end
end
