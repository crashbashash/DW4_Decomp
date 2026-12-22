-- gene06.lua
-- Runs when enemy group 6 is finished: restarts it while tower 0 stands (flag 169 off). Otherwise sets flag 133 and,
-- if groups 14, 15 and 16 are finished too (flags 141 to 143), opens door 4.
if be:FLGisOn(169) ~= 1 then
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-06", 1)
else
    be:FLGset(133, 1)
    if be:FLGisOn(141) + be:FLGisOn(142) + be:FLGisOn(143) == 3 then
        be:sd("MODELCTRL", "g_d2door", 4, "SQ_SWON", 30)
        be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT", 45)
    end
end
