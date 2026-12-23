-- matg07.lua
-- When all players stand in the area, shuts door 10 if it is open and starts enemy group 7, unless flag 106 says that
-- group is beaten. If a g_dwbutton2 switch had timed out (flag 119), it also turns both switches off and clears their
-- flags, so that the party can try for door 11 again.
if be:MATisAllPlayer() == 1 then
    -- Flag 106: group 7 is finished. gene07.lua sets it, matt04.lua clears it so that the group has to be fought
    -- again.
    if be:FLGisOn(106) ~= 1 then
        -- Flag 113: door 10 was opened with the two switches.
        if be:FLGisOn(113) == 1 then
            be:sd("MODELCTRL", "g_d2door", 10, "SQ_SWOF")
            be:sd("HITLANDMODEL", "doorwall11", 0, "ONHIT")
            be:FLGset(113, 0)
        end
        be:sd("GENERATER", nil, -1, "START", "GENE-07")
    end
    -- Flag 119: a switch went off before the other was hit. Since then the pair opens door 10 instead of door 11.
    if be:FLGisOn(119) == 1 then
        -- From now on these sequences of the switches begin at their label OFF. What looks different there is not
        -- known.
        be:sd("MODELCTRL", "g_dwbutton2", 0, "SETLABEL", "SQ_WAIT/OFF")
        be:sd("MODELCTRL", "g_dwbutton2", 1, "SETLABEL", "SQ_WAIT/OFF")
        be:sd("MODELCTRL", "g_dwbutton2", 0, "SETLABEL", "SQ_SWON/OFF")
        be:sd("MODELCTRL", "g_dwbutton2", 1, "SETLABEL", "SQ_SWON/OFF")
        be:sd("MODELCTRL", "g_dwbutton2", 0, "SETLABEL", "SQ_SWOF/OFF")
        be:sd("MODELCTRL", "g_dwbutton2", 1, "SETLABEL", "SQ_SWOF/OFF")
        be:sd("MODELCTRL", "g_dwbutton2", 0, "SQ_SWOF")
        be:sd("MODELCTRL", "g_dwbutton2", 1, "SQ_SWOF")
        -- Flags 117 and 118: switch 0 and switch 1 are on. With 119 cleared too, the pair opens door 11 again.
        be:FLGset(117, 0)
        be:FLGset(118, 0)
        be:FLGset(119, 0)
    end
end
