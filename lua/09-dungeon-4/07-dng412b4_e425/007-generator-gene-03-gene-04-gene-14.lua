-- matt13.lua
-- When a player enters or leaves this area while the second Trailmon line is idle, starts a run on it: 1 time in 20
-- one that goes with a station from 1 to 3, otherwise one of two others. While a player is in the area, enemy groups
-- 3, 4 and 14 are taken away and count as still to come.

-- g_r02mode: 0 the line is idle, 1 an ordinary run, 2 a run with a station; matt21.lua sets 3 when a player is in its
-- area, and the ride then leads back.
if g_r02mode == 0 then
    if be:SYSgetRandom(20) == 0 then
        -- The ride script rid_g_dtrailmon.lua uses the station to choose the camera scene and the rail's sequence.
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
        -- The other 19 times in 20: one of two runs without a station.
        if be:SYSgetRandom(2) == 0 then
            be:sd("MODELCTRL", "r_drail02", 1, "SQ_R0MOVE1", 0)
        else
            be:sd("MODELCTRL", "r_drail02", 1, "SQ_R0MOVE2", 0)
        end
        g_r02mode = 1
    end
end
if be:MATisPlayer() == 1 then
    -- Living enemies of these groups vanish; the groups can be started again from their own areas.
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-03")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-04")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-14")
end
