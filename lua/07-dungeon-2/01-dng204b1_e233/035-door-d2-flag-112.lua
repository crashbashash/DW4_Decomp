-- gene13.lua
-- When enemy group 13 is finished, starts it again as long as the dark tower stands (flag 127 off). Otherwise sets
-- flag 112 (group 13 finished) and opens doors 5 and 6 if groups 7, 12 and 14 are finished too.
if be:FLGisOn(127) ~= 1 then
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-13", 1)
else
    be:FLGset(112, 1)
    if be:FLGisOn(106) + be:FLGisOn(111) + be:FLGisOn(113) == 3 then
        be:sd("MODELCTRL", "g_d2door", 5, "SQ_SWON", 30)
        be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT", 45)
        be:sd("MODELCTRL", "g_d2door", 6, "SQ_SWON", 30)
        be:sd("HITLANDMODEL", "doorwall07", 0, "OFFHIT", 45)
    end
end
