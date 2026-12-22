-- matt12.lua
-- When a player enters or leaves this area and rail 3 is idle, starts a random movement on it, a special one with a
-- chance of 1 in 20. While a player is inside, enemy groups 21 and 23 are stopped and their living enemies taken
-- away.
if g_r04mode == 0 then
    if be:SYSgetRandom(20) == 0 then
        be:sd("MODELCTRL", "r_drail01", 3, "SQ_R4MOVE3", 0)
        g_r04mode = 2
    else
        if be:SYSgetRandom(2) == 0 then
            be:sd("MODELCTRL", "r_drail01", 3, "SQ_R0MOVE1", 0)
        else
            be:sd("MODELCTRL", "r_drail01", 3, "SQ_R0MOVE2", 0)
        end
        g_r04mode = 1
    end
end
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-21")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-23")
end
