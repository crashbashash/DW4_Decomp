-- matt13.lua
-- When a player enters or leaves this area while the second Trailmon line is idle, starts a run on it, by a small
-- chance one to a random one of three stations. While a player is in the area, enemy groups 3, 4 and 14 are taken
-- away.
if g_r02mode == 0 then
    if be:SYSgetRandom(20) == 0 then
        g_r02station = be:SYSgetRandom(3) + 1
        if g_r02station == 1 then
            be:sd("MODELCTRL", "r_drail02", 1, "SQ_R2MOVE1", 0)
        elseif g_r02station == 2 then
            be:sd("MODELCTRL", "r_drail02", 1, "SQ_R2MOVE2", 0)
        else
            be:sd("MODELCTRL", "r_drail02", 1, "SQ_R2MOVE3", 0)
        end
        g_r02mode = 2
    else
        if be:SYSgetRandom(2) == 0 then
            be:sd("MODELCTRL", "r_drail02", 1, "SQ_R0MOVE1", 0)
        else
            be:sd("MODELCTRL", "r_drail02", 1, "SQ_R0MOVE2", 0)
        end
        g_r02mode = 1
    end
end
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-03")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-04")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-14")
end
