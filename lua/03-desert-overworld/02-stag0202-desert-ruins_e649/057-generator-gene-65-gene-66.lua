-- mata02.lua
-- Runs when a player enters or leaves its area. The first time all players stand in it together, enemy groups 65 and
-- 66 start, once per visit (g_IFLG02). It asks for flag 63, which is on while SkullGreymon's fight in area mata05 is
-- due, but does the same either way. What the two groups contain is not known here.
if be:MATisAllPlayer() == 1 and g_IFLG02 ~= 1 then
    if be:FLGisOn(63) == 0 then
        be:sd("GENERATER", nil, -1, "START", "GENE-65")
        be:sd("GENERATER", nil, -1, "START", "GENE-66")
        g_IFLG02 = 1
    else
        be:sd("GENERATER", nil, -1, "START", "GENE-65")
        be:sd("GENERATER", nil, -1, "START", "GENE-66")
        g_IFLG02 = 1
    end
end
