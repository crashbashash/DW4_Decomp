-- matg10.lua
-- When a player enters the area, starts enemy group 12 and plays the fire sequence of pharaoh coffin 1. Happens once
-- per visit to the stage, and not at all if flag 144 (group 12 finished) was on when the stage was loaded.
if be:MATisPlayer() == 1 then
    if g_pharaoh12 ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-12")
        be:sd("MODELCTRL", "g_dpharocoffin", 1, "SQ_FIRE")
        g_pharaoh12 = 1
    else
        be:MATsetRun(0)
    end
end
