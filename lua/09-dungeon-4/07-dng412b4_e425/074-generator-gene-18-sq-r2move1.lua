-- matt10.lua
-- When a player enters or leaves the area while the second Trailmon line (rail 1) is idle, starts a random run on it;
-- 1 time in 20 it is a run to one of three stations. While a player is in the area, enemy group 18 is taken away and
-- counts as still to come.

-- g_r02mode is the state of the second line: 0 idle, 1 plain run, 2 run with a station. wat_r_drail02.lua sets it
-- back to 0; matt21.lua sets it to 3.
if g_r02mode == 0 then
    -- 1 chance in 20: a run with a station, 1 to 3, each with its own movement of the rail.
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
        -- Otherwise one of two plain runs without a station. How the two differ on the screen is not known.
        if be:SYSgetRandom(2) == 0 then
            be:sd("MODELCTRL", "r_drail02", 1, "SQ_R0MOVE1", 0)
        else
            be:sd("MODELCTRL", "r_drail02", 1, "SQ_R0MOVE2", 0)
        end
        g_r02mode = 1
    end
end
if be:MATisPlayer() == 1 then
    -- The living enemies of group 18 vanish; the group can be started again from its own area (matg18.lua).
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-18")
end
