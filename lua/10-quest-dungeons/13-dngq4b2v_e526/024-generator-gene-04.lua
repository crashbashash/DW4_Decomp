-- matg04.lua
-- When a player enters the area, takes enemy group 1 away, plays the fire sequence of pharaoh coffin 1 and starts
-- group 4. Group 4 is started only once per visit, and not if flag 123 (set when it is finished) is on.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-01")
    if be:FLGisOn(123) ~= 1 and g_gene04 ~= 1 then
        be:sd("MODELCTRL", "g_dpharocoffin", 1, "SQ_FIRE", 1)
        be:sd("GENERATER", nil, -1, "START", "GENE-04", 1)
        g_gene04 = 1
    end
end
