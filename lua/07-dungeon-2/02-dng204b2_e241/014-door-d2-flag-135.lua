-- gene08.lua
-- Runs when enemy group 8 is finished: restarts it while tower 1 stands (flag 170 off). Otherwise sets flag 135 and,
-- if groups 17, 18 and 19 are finished too (flags 144 to 146), opens door 6.
if be:FLGisOn(170) ~= 1 then
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-08", 1)
else
    be:FLGset(135, 1)
    if be:FLGisOn(144) + be:FLGisOn(145) + be:FLGisOn(146) == 3 then
        be:sd("MODELCTRL", "g_d2door", 6, "SQ_SWON", 30)
        be:sd("HITLANDMODEL", "doorwall07", 0, "OFFHIT", 45)
    end
end
