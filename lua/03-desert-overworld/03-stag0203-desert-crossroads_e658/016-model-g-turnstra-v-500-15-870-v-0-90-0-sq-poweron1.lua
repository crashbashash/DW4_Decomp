-- mate05.lua
-- Junction on track section 6: when a player enters the area, the straight-on and right-turn signs and the panel
-- appear, with straight on preset. Hitting a sign changes the choice. When nobody is in the area any more, they go
-- and the train is sent to section 3 (straight on) or 5 (right).
if be:MATisPlayer() == 1 then
    -- g_IFLG04 is 1 while the area is occupied, so that the signs are set up only once per passage.
    if g_IFLG04 ~= 1 then
        -- g_IFLG00 is the track section the train is on. Only a train on section 6 can turn off here.
        if g_IFLG00 == 6 then
            be:sd("MODELCTRL", "g_turnstra", 5, "GENERATE", "V<-500,15,-870>/V<0,-90,0>/SQ_POWERON1")
            be:sd("MODELCTRL", "g_turnright", 5, "GENERATE", "V<-500,15,-730>/V<0,-90,0>/SQ_POWERON2")
            be:sd("MODELCTRL", "j_panels0203", 0, "GENERATE", "V<0,0,0>/V<0,0,0>")
            -- The choice: 1 straight on, 2 turn off. hit_g_turnstra.lua and hit_g_turnright.lua change it when a sign
            -- is hit.
            g_IFLG01 = 1
        end
        g_IFLG04 = 1
    end
else
    -- The area is empty again: signs and panel go, and the choice takes effect.
    if g_IFLG00 == 6 then
        be:sd("MODELCTRL", "g_turnstra", 5, "SQ_POWEROF")
        be:sd("MODELCTRL", "g_turnright", 5, "SQ_POWEROF")
        be:sd("MODELCTRL", "j_panels0203", 0, "SQ_CLOSE", 10)
        if g_IFLG01 == 1 then
            -- SQ_CHANGEI1 puts the train on the straight track, SQ_CHANGEI2 below on the right-hand one.
            be:sd("MODELCTRL", "r_trainz02", 0, "SQ_CHANGEI1")
            -- g_IFLG02 keeps the section the train comes from.
            g_IFLG02 = g_IFLG00
            g_IFLG00 = 3
        else
            be:sd("MODELCTRL", "r_trainz02", 0, "SQ_CHANGEI2")
            g_IFLG02 = g_IFLG00
            g_IFLG00 = 5
        end
    end
    g_IFLG04 = 0
end
