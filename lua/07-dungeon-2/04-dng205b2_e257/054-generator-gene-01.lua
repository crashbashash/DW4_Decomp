-- matg01.lua
-- When a player enters the area, takes enemy group 7 away, starts group 1 and plays the fire sequence of pharaoh
-- coffin 0. Group 1 starts once per visit, and not if flag 133 (group 1 finished) was on when the stage was loaded.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-07")
    if g_pharaoh01 ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-01")
        be:sd("MODELCTRL", "g_dpharocoffin", 0, "SQ_FIRE")
        g_pharaoh01 = 1
    end
end
