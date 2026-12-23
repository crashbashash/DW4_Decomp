-- mate07.lua
-- Junction on track section 8: when a player enters the area, the straight-on and left-turn signs and the panel
-- appear, with straight on preset. Hitting a sign changes the choice. When nobody is in the area any more, the train
-- plays the chosen track change, but both choices lead to section 5.
if be:MATisPlayer() == 1 then
    -- g_IFLG05 is 1 while the area is occupied, so that the signs are set up only once. Other junctions use it too.
    if g_IFLG05 ~= 1 then
        -- g_IFLG00 is the track section the train is on. Only a train on section 8 can turn off here.
        if g_IFLG00 == 8 then
            be:sd("MODELCTRL", "g_turnstra", 7, "GENERATE", "V<970,15,1100>/V<0,0,0>/SQ_POWERON1")
            be:sd("MODELCTRL", "g_turnleft", 1, "GENERATE", "V<830,15,1100>/V<0,0,0>/SQ_POWERON2")
            be:sd("MODELCTRL", "j_panels0203", 0, "GENERATE", "V<0,0,0>/V<0,0,0>")
            -- The choice: 1 straight on, 2 turn off. hit_g_turnstra.lua and hit_g_turnleft.lua change it when a sign
            -- is hit.
            g_IFLG01 = 1
        end
        g_IFLG05 = 1
    end
else
    -- The area is empty again: signs and panel go, and the choice takes effect.
    if g_IFLG00 == 8 then
        be:sd("MODELCTRL", "g_turnstra", 7, "SQ_POWEROF")
        be:sd("MODELCTRL", "g_turnleft", 1, "SQ_POWEROF")
        be:sd("MODELCTRL", "j_panels0203", 0, "SQ_CLOSE", 10)
        -- g_IFLG02 keeps the section the train comes from.
        g_IFLG02 = g_IFLG00
        if g_IFLG01 == 1 then
            -- The two track changes differ, but the section after them is 5 either way. Why is not known.
            be:sd("MODELCTRL", "r_trainz02", 0, "SQ_CHANGEC1")
            g_IFLG00 = 5
        else
            be:sd("MODELCTRL", "r_trainz02", 0, "SQ_CHANGEC2")
            g_IFLG00 = 5
        end
    end
    g_IFLG05 = 0
end
