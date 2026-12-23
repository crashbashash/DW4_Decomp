-- mate00.lua
-- Junction on track section 1, run when a player enters or leaves the area. On entering, the straight-on and
-- right-turn signs and the panel appear, with straight on preset; players choose by hitting a sign. On leaving, they
-- go and the train runs on to section 7 (straight on) or 4 (right).
if be:MATisPlayer() == 1 then
    -- g_IFLG03 is 1 while the players are in the area, so that the signs are set up only once per visit.
    if g_IFLG03 ~= 1 then
        -- g_IFLG00 is the track section the train is on. On any other section this area shows no signs.
        if g_IFLG00 == 1 then
            be:sd("MODELCTRL", "g_turnstra", 0, "GENERATE", "V<-1400,15,130>/V<0,-90,0>/SQ_POWERON1")
            be:sd("MODELCTRL", "g_turnright", 0, "GENERATE", "V<-1400,15,270>/V<0,-90,0>/SQ_POWERON2")
            be:sd("MODELCTRL", "j_panels0203", 0, "GENERATE", "V<0,0,0>/V<0,0,0>")
            -- The choice: 1 straight on, 2 turn. The hit_ scripts of the signs change it.
            g_IFLG01 = 1
        end
        g_IFLG03 = 1
    end
else
    -- The area is left: signs off, panel closed, and the train takes the chosen track.
    if g_IFLG00 == 1 then
        be:sd("MODELCTRL", "g_turnstra", 0, "SQ_POWEROF")
        be:sd("MODELCTRL", "g_turnright", 0, "SQ_POWEROF")
        be:sd("MODELCTRL", "j_panels0203", 0, "SQ_CLOSE", 10)
        if g_IFLG01 == 1 then
            -- g_IFLG02 is the section the train came from. It decides which sequence moves the train; the last digit
            -- is 1 for straight on, 2 for right.
            if g_IFLG02 == 4 then
                be:sd("MODELCTRL", "r_trainz02", 0, "SQ_CHANGED1")
            elseif g_IFLG02 == 7 then
                be:sd("MODELCTRL", "r_trainz02", 0, "SQ_CHANGEG1")
            else
                be:sd("MODELCTRL", "r_trainz02", 0, "SQ_CHANGE01")
            end
            -- Remember this section as the previous one and make the chosen one the current one.
            g_IFLG02 = g_IFLG00
            g_IFLG00 = 7
        else
            if g_IFLG02 == 4 then
                be:sd("MODELCTRL", "r_trainz02", 0, "SQ_CHANGED2")
            elseif g_IFLG02 == 7 then
                be:sd("MODELCTRL", "r_trainz02", 0, "SQ_CHANGEG2")
            else
                be:sd("MODELCTRL", "r_trainz02", 0, "SQ_CHANGE02")
            end
            g_IFLG02 = g_IFLG00
            g_IFLG00 = 4
        end
    end
    g_IFLG03 = 0
end
