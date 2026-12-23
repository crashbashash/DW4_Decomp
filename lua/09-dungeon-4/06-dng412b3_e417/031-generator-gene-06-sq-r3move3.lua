-- matt09.lua
-- When a player enters or leaves this area and rail 2 is idle, sets its Trailmon moving, with a chance of 1 in 20 by
-- a special movement (mode 2). wat_r_drail01.lua sets the mode back afterwards. While a player is inside, enemy group
-- 6 is stopped and its living enemies are taken away; matg06.lua can start it again while it is not beaten.

-- g_r03mode: 0 idle, 1 ordinary movement, 2 special movement. The ride script does not ask for the mode of this rail.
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
    -- The enemies taken away count as still to come, so the group is not finished by this.
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-06")
end
