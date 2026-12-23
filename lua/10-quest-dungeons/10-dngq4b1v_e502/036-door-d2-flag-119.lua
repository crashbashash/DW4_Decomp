-- matg07.lua
-- When all players stand in the area, starts enemy group 7 unless flag 106 (group 7 finished) is on, first shutting
-- door 10 if it is open (flag 113). If flag 119 (a wall button has gone off again) is on, it also puts both wall
-- buttons back to off and clears their flags, so that they can be used anew.
if be:MATisAllPlayer() == 1 then
    -- gene07.lua sets flag 106 when the group is beaten and opens doors 8 and 9; matt04.lua clears it, so the fight
    -- can come again.
    if be:FLGisOn(106) ~= 1 then
        -- Flag 113: door 10 has been opened with the two wall buttons.
        if be:FLGisOn(113) == 1 then
            be:sd("MODELCTRL", "g_d2door", 10, "SQ_SWOF")
            be:sd("HITLANDMODEL", "doorwall11", 0, "ONHIT")
            be:FLGset(113, 0)
        end
        be:sd("GENERATER", nil, -1, "START", "GENE-07")
    end
    -- While flag 119 is on, hitting both buttons opens door 10; while it is off, door 11. Clearing it below makes
    -- them work for door 11 again.
    if be:FLGisOn(119) == 1 then
        -- From now on the buttons' sequences for waiting, on and off begin at their label OFF. What differs there is
        -- not known.
        be:sd("MODELCTRL", "g_dwbutton2", 0, "SETLABEL", "SQ_WAIT/OFF")
        be:sd("MODELCTRL", "g_dwbutton2", 1, "SETLABEL", "SQ_WAIT/OFF")
        be:sd("MODELCTRL", "g_dwbutton2", 0, "SETLABEL", "SQ_SWON/OFF")
        be:sd("MODELCTRL", "g_dwbutton2", 1, "SETLABEL", "SQ_SWON/OFF")
        be:sd("MODELCTRL", "g_dwbutton2", 0, "SETLABEL", "SQ_SWOF/OFF")
        be:sd("MODELCTRL", "g_dwbutton2", 1, "SETLABEL", "SQ_SWOF/OFF")
        be:sd("MODELCTRL", "g_dwbutton2", 0, "SQ_SWOF")
        be:sd("MODELCTRL", "g_dwbutton2", 1, "SQ_SWOF")
        -- Flags 117 and 118: button 0 and button 1 are on.
        be:FLGset(117, 0)
        be:FLGset(118, 0)
        be:FLGset(119, 0)
    end
end
