-- brk_g_numez01.lua
-- When one of the three g_numez01 objects breaks, stops the enemy group that belongs to it (54, 16 or 19) and sets
-- flag 349, 350 or 351, so that the object is not placed again when the stage is next entered.
if be:MDLgetRamNo() == 0 then
    be:sd("GENERATER", nil, -1, "STOP", "GENE-54")
    be:FLGset(349, 1)
elseif be:MDLgetRamNo() == 1 then
    be:sd("GENERATER", nil, -1, "STOP", "GENE-16")
    be:FLGset(350, 1)
elseif be:MDLgetRamNo() == 2 then
    be:sd("GENERATER", nil, -1, "STOP", "GENE-19")
    be:FLGset(351, 1)
end
