-- matg05.lua
-- When a player enters the area, takes enemy groups 7, 8 and 9 away, plays the SQ_DDMG sequence on the g_dcap objects
-- 8 to 10, and starts enemy group 5 unless it was already finished (flag 143).
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-07")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-08")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-09")
    local local_0
    for ramNo = 8, 10 do
        be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
    end
    if be:FLGisOn(143) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-05", 1)
    end
end
