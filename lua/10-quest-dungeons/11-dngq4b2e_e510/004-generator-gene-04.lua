-- matg04.lua
-- When a player enters the area, takes enemy group 1 away. Unless flag 123 (set when group 4 is finished) is on, it
-- also plays the fire sequence of pharaoh coffin 1 and starts enemy group 4, once per visit to the stage.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-01")
    if be:FLGisOn(123) ~= 1 and g_gene04 ~= 1 then
        be:sd("MODELCTRL", "g_dpharocoffin", 1, "SQ_FIRE", 1)
        be:sd("GENERATER", nil, -1, "START", "GENE-04", 1)
        g_gene04 = 1
    end
end
