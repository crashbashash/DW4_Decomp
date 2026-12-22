-- matg07.lua
-- When a player enters the area, starts enemy group 7 and plays the SQ_FIRE sequence on one of the bushes, unless the
-- group was already finished (flag 145).
if be:MATisPlayer() == 1 then
    if be:FLGisOn(145) ~= 1 then
        be:sd("MODELCTRL", "g_dbush02", 9, "SQ_FIRE")
        be:sd("GENERATER", nil, -1, "START", "GENE-07")
    end
    be:MATsetRun(0)
end
