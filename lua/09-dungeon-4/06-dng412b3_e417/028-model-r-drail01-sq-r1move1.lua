-- matt03.lua
-- When a player enters or leaves this area and rail 0 is idle (g_r01mode is 0), starts one of its two movements,
-- chosen at random, and marks the rail as busy. wat_r_drail01.lua, called by a sequence of the rail, hides the
-- Trailmon that runs on it and sets the mode back. How the two movements differ is not known.
if g_r01mode == 0 then
    if be:SYSgetRandom(2) == 0 then
        be:sd("MODELCTRL", "r_drail01", 0, "SQ_R1MOVE1", 0)
    else
        be:sd("MODELCTRL", "r_drail01", 0, "SQ_R1MOVE2", 0)
    end
    g_r01mode = 1
end
