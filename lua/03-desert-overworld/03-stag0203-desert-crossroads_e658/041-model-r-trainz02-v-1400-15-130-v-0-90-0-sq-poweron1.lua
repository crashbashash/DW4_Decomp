-- mate00.lua
-- Junction on track section 1: when a player enters, shows the straight and right switches and a panel, with straight
-- preset. When the area is left, removes them and sends the trolley on to section 7 (straight) or 4 (right).
if be:MATisPlayer() == 1 then
    if g_IFLG03 ~= 1 then
        if g_IFLG00 == 1 then
            be:sd("MODELCTRL", "g_turnstra", 0, "GENERATE", "V<-1400,15,130>/V<0,-90,0>/SQ_POWERON1")
            be:sd("MODELCTRL", "g_turnright", 0, "GENERATE", "V<-1400,15,270>/V<0,-90,0>/SQ_POWERON2")
            be:sd("MODELCTRL", "j_panels0203", 0, "GENERATE", "V<0,0,0>/V<0,0,0>")
            g_IFLG01 = 1
        end
        g_IFLG03 = 1
    end
else
    if g_IFLG00 == 1 then
        be:sd("MODELCTRL", "g_turnstra", 0, "SQ_POWEROF")
        be:sd("MODELCTRL", "g_turnright", 0, "SQ_POWEROF")
        be:sd("MODELCTRL", "j_panels0203", 0, "SQ_CLOSE", 10)
        if g_IFLG01 == 1 then
            if g_IFLG02 == 4 then
                be:sd("MODELCTRL", "r_trainz02", 0, "SQ_CHANGED1")
            elseif g_IFLG02 == 7 then
                be:sd("MODELCTRL", "r_trainz02", 0, "SQ_CHANGEG1")
            else
                be:sd("MODELCTRL", "r_trainz02", 0, "SQ_CHANGE01")
            end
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
