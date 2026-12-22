-- matf04.lua
-- When all players are in this area while the trolley is on track section 10 (g_IFLG00), places cannons 8 and 9
-- beside the track, already working. Does nothing if cannon 8 is still there.
if be:MATisAllPlayer() == 1 then
    if g_matf04on ~= 1 and g_IFLG00 == 10 and be:MDLisLive("g_cannonz06", 8) ~= 1 then
        be:sd("MODELCTRL", "g_cannonz06", 8, "GENERATE", "V<2500,15,100>/V<0,-60,0>/SQ_POWERON")
        be:sd("MODELCTRL", "g_cannonz06", 9, "GENERATE", "V<2500,15,300>/V<0,-120,0>/SQ_POWERON")
    end
    g_matf04on = 1
else
    g_matf04on = 0
end
