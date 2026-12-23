-- mate08.lua
-- Junction on track section 9: when a player enters the area, the straight-on and left-turn signs and the panel
-- appear, with straight on preset. Hitting a sign changes the choice. When nobody is in the area any more, they go
-- and the train is sent to section 6 (straight on) or 20 (left).
if be:MATisPlayer() == 1 then
    -- g_IFLG05 is 1 while the area is occupied, so that the signs are set up only once. Other junctions use it too.
    if g_IFLG05 ~= 1 then
        -- g_IFLG00 is the track section the train is on. Only a train on section 9 can turn off here.
        if g_IFLG00 == 9 then
            be:sd("MODELCTRL", "g_turnstra", 8, "GENERATE", "V<-1630,15,-600>/V<0,0,0>/SQ_POWERON1")
            be:sd("MODELCTRL", "g_turnleft", 2, "GENERATE", "V<-1770,15,-600>/V<0,0,0>/SQ_POWERON2")
            be:sd("MODELCTRL", "j_panels0203", 0, "GENERATE", "V<0,0,0>/V<0,0,0>")
            -- The choice: 1 straight on, 2 turn off. hit_g_turnstra.lua and hit_g_turnleft.lua change it when a sign
            -- is hit.
            g_IFLG01 = 1
        end
        g_IFLG05 = 1
    end
else
    -- The area is empty again: signs and panel go, and the choice takes effect.
    if g_IFLG00 == 9 then
        be:sd("MODELCTRL", "g_turnstra", 8, "SQ_POWEROF")
        be:sd("MODELCTRL", "g_turnleft", 2, "SQ_POWEROF")
        be:sd("MODELCTRL", "j_panels0203", 0, "SQ_CLOSE", 10)
        if g_IFLG01 == 1 then
            -- SQ_CHANGEE1 puts the train on the straight track, SQ_CHANGEE2 below on the left-hand one.
            be:sd("MODELCTRL", "r_trainz02", 0, "SQ_CHANGEE1")
            -- g_IFLG02 keeps the section the train comes from.
            g_IFLG02 = g_IFLG00
            g_IFLG00 = 6
        else
            be:sd("MODELCTRL", "r_trainz02", 0, "SQ_CHANGEE2")
            g_IFLG02 = g_IFLG00
            -- Section 20 is the one with gate sign 0 (mate09.lua).
            g_IFLG00 = 20
        end
    end
    g_IFLG05 = 0
end
