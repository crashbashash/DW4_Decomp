-- matt05.lua
-- Runs when a player enters or leaves the area. If the first Trailmon line (rail 0) is idle, it sends the Trailmon on
-- a random run, with a chance of 1 in 20 to one of its three stations. While a player is here, enemy groups 8 and 9
-- are taken away; unless finished, they can come again later.

-- g_r01mode: 0 idle, 1 a run without a station, 2 a run to a station, 3 set by matt20.lua, after which no random run
-- starts. wat_r_drail02.lua sets it back when a run is over.
if g_r01mode == 0 then
    if be:SYSgetRandom(20) == 0 then
        -- Which of the three stations this run goes to. Where they lie is not shown here.
        g_r01station = be:SYSgetRandom(3) + 1
        if g_r01station == 1 then
            -- The rail's sequence makes the Trailmon move and stop, through tr1_r_drail02.lua.
            be:sd("MODELCTRL", "r_drail02", 0, "SQ_R1MOVE1", 0)
        elseif g_r01station == 2 then
            be:sd("MODELCTRL", "r_drail02", 0, "SQ_R1MOVE2", 0)
        else
            be:sd("MODELCTRL", "r_drail02", 0, "SQ_R1MOVE3", 0)
        end
        g_r01mode = 2
    else
        -- The usual case: one of two runs without a station.
        if be:SYSgetRandom(2) == 0 then
            be:sd("MODELCTRL", "r_drail02", 0, "SQ_R0MOVE1", 0)
        else
            be:sd("MODELCTRL", "r_drail02", 0, "SQ_R0MOVE2", 0)
        end
        g_r01mode = 1
    end
end
if be:MATisPlayer() == 1 then
    -- STOPREVERS removes the living enemies and counts them as still to come.
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-08")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-09")
end
