-- gene15.lua
-- When enemy group 15 is finished, restarts it as long as dark tower 0 stands (flag 169 off). Once the tower is
-- destroyed, sets flag 142 and opens door 4 if groups 6, 14 and 16 are finished too.
if be:FLGisOn(169) ~= 1 then
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-15", 1)
else
    be:FLGset(142, 1)
    if be:FLGisOn(133) + be:FLGisOn(141) + be:FLGisOn(143) == 3 then
        be:sd("MODELCTRL", "g_d2door", 4, "SQ_SWON", 30)
        be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT", 45)
    end
end
