-- matt10.lua
-- When a player enters or leaves this area and rail 3 is idle, sets its Trailmon moving, with a chance of 1 in 20 by
-- the special movement of mode 2, in which the ride script takes the party on the outward trip. While a player is
-- inside, enemy groups 16 and 17 are stopped and their living enemies taken away; matg16.lua and matg17.lua can start
-- them again while they are not beaten.

-- g_r04mode: 0 idle, 1 ordinary movement, 2 outward ride, 3 ride back (matt15.lua). wat_r_drail01.lua sets it back.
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
    -- The enemies taken away count as still to come, so the groups are not finished by this.
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-16")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-17")
end
