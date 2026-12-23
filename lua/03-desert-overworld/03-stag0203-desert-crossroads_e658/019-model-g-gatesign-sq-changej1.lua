-- mate10.lua
-- Switches on gate sign 1 when a player enters the area. Hitting the sign opens its sand gate. When nobody is in the
-- area any more and the train is on track section 21, it goes to section 22 if the sign was hit, otherwise to section
-- 10, where the crash areas are, and the sign is switched off.
if be:MATisPlayer() == 1 then
    -- g_IFLG05 is 1 while the area is occupied, so that this is done only once. Other junctions use it too.
    if g_IFLG05 ~= 1 then
        -- The sign comes on whatever section the train is on; why the section is not checked here is not known.
        be:sd("MODELCTRL", "g_gatesign", 1, "SQ_POWERON")
        -- 2 means not hit. hit_g_gatesign.lua sets it to 1 when a player hits the sign.
        g_IFLG01 = 2
        g_IFLG05 = 1
    end
else
    -- g_IFLG00 is the track section the train is on.
    if g_IFLG00 == 21 then
        if g_IFLG01 == 1 then
            -- The sign was hit: the train takes the way to section 22.
            be:sd("MODELCTRL", "r_trainz02", 0, "SQ_CHANGEJ1")
            -- g_IFLG02 keeps the section the train comes from.
            g_IFLG02 = g_IFLG00
            g_IFLG00 = 22
        else
            -- The sign was not hit: section 10, on which matz01.lua to matz03.lua play the crash.
            be:sd("MODELCTRL", "r_trainz02", 0, "SQ_CHANGEJ2")
            g_IFLG02 = g_IFLG00
            g_IFLG00 = 10
        end
        be:sd("MODELCTRL", "g_gatesign", 1, "SQ_POWEROF")
    end
    g_IFLG05 = 0
end
