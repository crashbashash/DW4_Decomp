-- matf01.lua
-- When a player enters the area on track section 4, not coming from section 1, places cannons 2 and 3 beside the
-- track, already working. It does so only if cannon 2 is already there, while the similar cannon scripts ask that
-- their cannon is not there; whether this is a mistake is not known.
if be:MATisPlayer() == 1 then
    -- g_matf01on is 1 while somebody is in the area, so that this is done once per visit.
    if g_matf01on ~= 1 then
        -- g_IFLG00 is the current track section, g_IFLG02 the one before. For trains from section 1, matf00.lua
        -- places cannons 0 and 1.
        if g_IFLG00 == 4 and g_IFLG02 ~= 1 and be:MDLisLive("g_cannonz06", 2) == 1 then
            be:sd("MODELCTRL", "g_cannonz06", 2, "GENERATE", "V<700,15,500>/V<0,-60,0>/SQ_POWERON")
            be:sd("MODELCTRL", "g_cannonz06", 3, "GENERATE", "V<700,15,700>/V<0,-120,0>/SQ_POWERON")
        end
        g_matf01on = 1
    end
else
    g_matf01on = 0
end
