-- matt03.lua
-- When a player enters or leaves this area and rail 0 is idle, starts one of its two movements, chosen at random, and
-- marks the rail as busy.
if g_r01mode == 0 then
    if be:SYSgetRandom(2) == 0 then
        be:sd("MODELCTRL", "r_drail01", 0, "SQ_R1MOVE1", 0)
    else
        be:sd("MODELCTRL", "r_drail01", 0, "SQ_R1MOVE2", 0)
    end
    g_r01mode = 1
end
