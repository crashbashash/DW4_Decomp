-- mate03.lua
-- Junction on track section 4: when a player enters, shows the straight and right switches and a panel, with straight
-- preset. When the area is left, removes them and sends the trolley on to section 5 (straight) or 1 (right).
if be:MATisPlayer() == 1 then
    if g_IFLG03 ~= 1 then
        if g_IFLG00 == 4 then
            be:sd("MODELCTRL", "g_turnstra", 3, "GENERATE", "V<1900,15,270>/V<0,90,0>/SQ_POWERON1")
            be:sd("MODELCTRL", "g_turnright", 3, "GENERATE", "V<1900,15,130>/V<0,90,0>/SQ_POWERON2")
            be:sd("MODELCTRL", "j_panels0203", 0, "GENERATE", "V<0,0,0>/V<0,0,0>")
            g_IFLG01 = 1
        end
        g_IFLG03 = 1
    end
else
    if g_IFLG00 == 4 then
        be:sd("MODELCTRL", "g_turnstra", 3, "SQ_POWEROF")
        be:sd("MODELCTRL", "g_turnright", 3, "SQ_POWEROF")
        be:sd("MODELCTRL", "j_panels0203", 0, "SQ_CLOSE", 10)
        if g_IFLG01 == 1 then
            if g_IFLG02 == 1 then
                be:sd("MODELCTRL", "r_trainz02", 0, "SQ_CHANGEA1")
            else
                be:sd("MODELCTRL", "r_trainz02", 0, "SQ_CHANGEB1")
            end
            g_IFLG02 = g_IFLG00
            g_IFLG00 = 5
        else
            if g_IFLG02 == 1 then
                be:sd("MODELCTRL", "r_trainz02", 0, "SQ_CHANGEA2")
            else
                be:sd("MODELCTRL", "r_trainz02", 0, "SQ_CHANGEB2")
            end
            g_IFLG02 = g_IFLG00
            g_IFLG00 = 1
        end
    end
    g_IFLG03 = 0
end
