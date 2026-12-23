-- matt04.lua, matt05.lua, matt06.lua
-- When a player enters or leaves one of these areas and rail 1 is idle, sets its Trailmon moving: with a chance of 1
-- in 20 by a special movement (mode 2), otherwise by one of two ordinary ones (mode 1). In mode 2 the ride script
-- rid_g_dtrailmon.lua takes the party on the outward trip. wat_r_drail01.lua sets the mode back afterwards.

-- g_r02mode: 0 idle, 1 ordinary movement, 2 outward ride, 3 ride back (set by matt13.lua at the other end).
if g_r02mode == 0 then
    if be:SYSgetRandom(20) == 0 then
        be:sd("MODELCTRL", "r_drail01", 1, "SQ_R2MOVE3", 0)
        g_r02mode = 2
    else
        if be:SYSgetRandom(2) == 0 then
            be:sd("MODELCTRL", "r_drail01", 1, "SQ_R0MOVE1", 0)
        else
            be:sd("MODELCTRL", "r_drail01", 1, "SQ_R0MOVE2", 0)
        end
        g_r02mode = 1
    end
end
