-- mate09.lua
-- Switches on gate sign 0 when a player enters the area. Hitting the sign opens its sand gate and sets g_IFLG01 to 1.
-- When the area is left on track section 20, the train goes on to section 21 if the sign was hit, otherwise to
-- section 10, where the crash areas are, and the sign goes off.
if be:MATisPlayer() == 1 then
    -- g_IFLG05 is 1 while the players are in the area, so that the sign is switched on only once per visit.
    if g_IFLG05 ~= 1 then
        be:sd("MODELCTRL", "g_gatesign", 0, "SQ_POWERON")
        -- 2 means the sign has not been hit; hit_g_gatesign.lua sets it to 1.
        g_IFLG01 = 2
        g_IFLG05 = 1
    end
else
    -- g_IFLG00 is the track section the train is on.
    if g_IFLG00 == 20 then
        if g_IFLG01 == 1 then
            be:sd("MODELCTRL", "r_trainz02", 0, "SQ_CHANGEI1")
            -- g_IFLG02 keeps the section the train came from; the junction scripts choose the train's sequence by it.
            g_IFLG02 = g_IFLG00
            g_IFLG00 = 21
        else
            be:sd("MODELCTRL", "r_trainz02", 0, "SQ_CHANGEI2")
            g_IFLG02 = g_IFLG00
            g_IFLG00 = 10
        end
        be:sd("MODELCTRL", "g_gatesign", 0, "SQ_POWEROF")
    end
    g_IFLG05 = 0
end
