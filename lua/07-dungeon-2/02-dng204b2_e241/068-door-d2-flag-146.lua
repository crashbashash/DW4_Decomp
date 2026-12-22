-- gene19.lua
-- When enemy group 19 is finished, starts it again as long as the dark tower has not been destroyed (flag 170).
-- Afterwards sets flag 146 and opens door 6 if groups 8, 17 and 18 are finished too (flags 135, 144, 145).
if be:FLGisOn(170) ~= 1 then
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-19", 1)
else
    be:FLGset(146, 1)
    if be:FLGisOn(135) + be:FLGisOn(144) + be:FLGisOn(145) == 3 then
        be:sd("MODELCTRL", "g_d2door", 6, "SQ_SWON", 30)
        be:sd("HITLANDMODEL", "doorwall07", 0, "OFFHIT", 45)
    end
end
