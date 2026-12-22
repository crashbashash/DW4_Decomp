-- matt07.lua
-- When a player enters or leaves the area and rail 0 is idle, starts one of its movements at random, with a 1 in 20
-- chance of one that goes with a station from 1 to 3. While a player is in the area, enemy groups 4 and 5 are taken
-- away.
if g_r01mode == 0 then
    if be:SYSgetRandom(20) == 0 then
        g_r01station = be:SYSgetRandom(3) + 1
        if g_r01station == 1 then
            be:sd("MODELCTRL", "r_drail02", 0, "SQ_R1MOVE1", 0)
        elseif g_r01station == 2 then
            be:sd("MODELCTRL", "r_drail02", 0, "SQ_R1MOVE2", 0)
        else
            be:sd("MODELCTRL", "r_drail02", 0, "SQ_R1MOVE3", 0)
        end
        g_r01mode = 2
    else
        if be:SYSgetRandom(2) == 0 then
            be:sd("MODELCTRL", "r_drail02", 0, "SQ_R0MOVE1", 0)
        else
            be:sd("MODELCTRL", "r_drail02", 0, "SQ_R0MOVE2", 0)
        end
        g_r01mode = 1
    end
end
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-04")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-05")
end
