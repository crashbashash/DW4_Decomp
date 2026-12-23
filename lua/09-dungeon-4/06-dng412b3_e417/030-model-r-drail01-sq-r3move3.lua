-- matt07.lua, matt08.lua
-- When a player enters or leaves one of these areas and rail 2 is idle, sets its Trailmon moving: with a chance of 1
-- in 20 by a special movement (mode 2), otherwise by one of two ordinary ones (mode 1). wat_r_drail01.lua sets the
-- mode back afterwards. The ride script has one trip for this rail and does not ask for the mode.

-- g_r03mode: 0 idle, 1 ordinary movement, 2 special movement.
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
