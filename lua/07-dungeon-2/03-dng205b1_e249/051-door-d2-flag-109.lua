-- gene10.lua
-- When enemy group 10 is finished, starts it anew as long as tower 0 stands (flag 131 off). Once the tower is
-- destroyed, sets flag 109 and opens doors 4 and 5 if groups 5, 11 and 12 are beaten too.
if be:FLGisOn(131) ~= 1 then
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-10", 1)
else
    be:FLGset(109, 1)
    if be:FLGisOn(104) + be:FLGisOn(110) + be:FLGisOn(111) == 3 then
        be:sd("MODELCTRL", "g_d2door", 4, "SQ_SWON", 30)
        be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT", 45)
        be:sd("MODELCTRL", "g_d2door", 5, "SQ_SWON", 30)
        be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT", 45)
    end
end
