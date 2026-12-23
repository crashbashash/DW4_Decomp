-- matt09.lua, matt11.lua
-- Runs when a player enters or leaves one of two areas. If the second Trailmon line (rail 1) is idle, it sends the
-- Trailmon on a random run, with a chance of 1 in 20 to one of its three stations. While a player is here, enemy
-- group 17 is taken away; unless finished, it can come again later.

-- g_r02mode: 0 idle, 1 a run without a station, 2 a run to a station, 3 set by matt21.lua, after which no random run
-- starts. wat_r_drail02.lua sets it back when a run is over.
if g_r02mode == 0 then
    if be:SYSgetRandom(20) == 0 then
        -- Which of the three stations this run goes to. Where they lie is not shown here.
        g_r02station = be:SYSgetRandom(3) + 1
        if g_r02station == 1 then
            -- The SQ_R2MOVE sequences are this line's runs to a station; the first line has SQ_R1MOVE.
            be:sd("MODELCTRL", "r_drail02", 1, "SQ_R2MOVE1", 0)
        elseif g_r02station == 2 then
            be:sd("MODELCTRL", "r_drail02", 1, "SQ_R2MOVE2", 0)
        else
            be:sd("MODELCTRL", "r_drail02", 1, "SQ_R2MOVE3", 0)
        end
        g_r02mode = 2
    else
        -- The usual case: one of two runs without a station. Both lines use the same SQ_R0MOVE sequences.
        if be:SYSgetRandom(2) == 0 then
            be:sd("MODELCTRL", "r_drail02", 1, "SQ_R0MOVE1", 0)
        else
            be:sd("MODELCTRL", "r_drail02", 1, "SQ_R0MOVE2", 0)
        end
        g_r02mode = 1
    end
end
if be:MATisPlayer() == 1 then
    -- STOPREVERS removes the living enemies and counts them as still to come.
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-17")
end
