-- matg04.lua
-- Takes enemy group 1 away when a player enters the area, then sets off pharaoh coffin 1 and starts group 4, once per
-- visit to the stage and only while flag 123 (group 4 finished) is off.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-01")
    if be:FLGisOn(123) ~= 1 and g_gene04 ~= 1 then
        be:sd("MODELCTRL", "g_dpharocoffin", 1, "SQ_FIRE", 1)
        be:sd("GENERATER", nil, -1, "START", "GENE-04", 1)
        g_gene04 = 1
    end
end
