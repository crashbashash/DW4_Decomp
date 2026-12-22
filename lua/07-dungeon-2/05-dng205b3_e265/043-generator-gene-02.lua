-- matg02.lua
-- The first time a player enters the area, plays the fire sequence of the pharaoh's coffin and starts enemy group 2.
-- A script global keeps it from happening again until the stage is left.
if be:MATisPlayer() == 1 then
    if g_pharaoh02 ~= 1 then
        be:sd("MODELCTRL", "g_dpharocoffin", 0, "SQ_FIRE")
        be:sd("GENERATER", nil, -1, "START", "GENE-02")
        g_pharaoh02 = 1
    end
    be:MATsetRun(0)
end
