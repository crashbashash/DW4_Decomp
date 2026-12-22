-- matf08.lua
-- When a player enters this area with the trolley on track section 20 (g_IFLG00), places cannons 16 and 17, already
-- working. Does nothing if cannon 16 is still there.
if be:MATisPlayer() == 1 then
    if g_matf08on ~= 1 then
        if g_IFLG00 == 20 and be:MDLisLive("g_cannonz06", 16) ~= 1 then
            be:sd("MODELCTRL", "g_cannonz06", 16, "GENERATE", "V<-1400,15,-1300>/V<0,30,0>/SQ_POWERON")
            be:sd("MODELCTRL", "g_cannonz06", 17, "GENERATE", "V<-1200,15,-1300>/V<0,-30,0>/SQ_POWERON")
        end
        g_matf08on = 1
    end
else
    g_matf08on = 0
end
