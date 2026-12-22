-- matf00.lua
-- When a player enters the area, sets up cannons 0 and 1 beside the track if cannon 0 is not there yet. They come on
-- track section 4 reached from section 1, or on section 5, and face according to the section.
if be:MATisPlayer() == 1 then
    if g_matf00on ~= 1 then
        if g_IFLG00 == 4 and g_IFLG02 == 1 then
            if be:MDLisLive("g_cannonz06", 0) ~= 1 then
                be:sd("MODELCTRL", "g_cannonz06", 0, "GENERATE", "V<-300,15,500>/V<0,-60,0>/SQ_POWERON")
                be:sd("MODELCTRL", "g_cannonz06", 1, "GENERATE", "V<-300,15,700>/V<0,-120,0>/SQ_POWERON")
            end
        elseif g_IFLG00 == 5 and be:MDLisLive("g_cannonz06", 0) ~= 1 then
            be:sd("MODELCTRL", "g_cannonz06", 0, "GENERATE", "V<-300,15,500>/V<0,60,0>/SQ_POWERON")
            be:sd("MODELCTRL", "g_cannonz06", 1, "GENERATE", "V<-300,15,700>/V<0,120,0>/SQ_POWERON")
        end
        g_matf00on = 1
    end
else
    g_matf00on = 0
end
