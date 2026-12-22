-- gene14.lua
-- When enemy group 14 is finished, starts it anew as long as tower 1 stands (flag 132 off). Once the tower is
-- destroyed, sets flag 113 and opens door 6 if groups 8, 13 and 15 are beaten too.
if be:FLGisOn(132) ~= 1 then
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-14", 1)
else
    be:FLGset(113, 1)
    if be:FLGisOn(107) + be:FLGisOn(112) + be:FLGisOn(114) == 3 then
        be:sd("MODELCTRL", "g_d2door", 6, "SQ_SWON", 30)
        be:sd("HITLANDMODEL", "doorwall07", 0, "OFFHIT", 45)
    end
end
