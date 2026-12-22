-- matt09.lua
-- When a player enters or leaves this area and rail 2 is idle, starts a random movement on it, a special one with a
-- chance of 1 in 20. While a player is inside, enemy group 6 is stopped and its living enemies are taken away.
if g_r03mode == 0 then
    if be:SYSgetRandom(20) == 0 then
        be:sd("MODELCTRL", "r_drail01", 2, "SQ_R3MOVE3", 0)
        g_r03mode = 2
    else
        if be:SYSgetRandom(2) == 0 then
            be:sd("MODELCTRL", "r_drail01", 2, "SQ_R3MOVE1", 0)
        else
            be:sd("MODELCTRL", "r_drail01", 2, "SQ_R3MOVE2", 0)
        end
        g_r03mode = 1
    end
end
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-06")
end
