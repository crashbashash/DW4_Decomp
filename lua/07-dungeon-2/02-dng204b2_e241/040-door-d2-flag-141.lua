-- gene14.lua
-- When enemy group 14 is finished, restarts it as long as dark tower 0 stands (flag 169 off). Once the tower is
-- destroyed, sets flag 141 and opens door 4 if groups 6, 15 and 16 are finished too.
if be:FLGisOn(169) ~= 1 then
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-14", 1)
else
    be:FLGset(141, 1)
    if be:FLGisOn(133) + be:FLGisOn(142) + be:FLGisOn(143) == 3 then
        be:sd("MODELCTRL", "g_d2door", 4, "SQ_SWON", 30)
        be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT", 45)
    end
end
