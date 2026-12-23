-- matg07.lua
-- When all players stand in the area, closes door 10 behind them if it is open and starts enemy group 7, unless flag
-- 106 (group finished) is on. If one of the two g_dwbutton2 buttons had gone off (flag 119), it also resets both, so
-- that the party can try again to open door 11 with them.
if be:MATisAllPlayer() == 1 then
    -- Flag 106: group 7 is beaten. matt04.lua clears it and resets the group when all players are in its area, so
    -- that the group can be fought again.
    if be:FLGisOn(106) ~= 1 then
        -- Flag 113: door 10 has been opened with the two buttons. doorwall11 is the invisible wall in it.
        if be:FLGisOn(113) == 1 then
            be:sd("MODELCTRL", "g_d2door", 10, "SQ_SWOF")
            be:sd("HITLANDMODEL", "doorwall11", 0, "ONHIT")
            be:FLGset(113, 0)
        end
        be:sd("GENERATER", nil, -1, "START", "GENE-07")
    end
    -- Flag 119: a button has gone off again after use. While it is on, the two buttons open door 10; while it is off,
    -- door 11. So after a missed try the party has to come here first.
    if be:FLGisOn(119) == 1 then
        -- From now on the buttons' sequences for waiting, on and off begin at their label OFF. How that looks is not
        -- known.
        be:sd("MODELCTRL", "g_dwbutton2", 0, "SETLABEL", "SQ_WAIT/OFF")
        be:sd("MODELCTRL", "g_dwbutton2", 1, "SETLABEL", "SQ_WAIT/OFF")
        be:sd("MODELCTRL", "g_dwbutton2", 0, "SETLABEL", "SQ_SWON/OFF")
        be:sd("MODELCTRL", "g_dwbutton2", 1, "SETLABEL", "SQ_SWON/OFF")
        be:sd("MODELCTRL", "g_dwbutton2", 0, "SETLABEL", "SQ_SWOF/OFF")
        be:sd("MODELCTRL", "g_dwbutton2", 1, "SETLABEL", "SQ_SWOF/OFF")
        be:sd("MODELCTRL", "g_dwbutton2", 0, "SQ_SWOF")
        be:sd("MODELCTRL", "g_dwbutton2", 1, "SQ_SWOF")
        -- 117 and 118: button 0 and button 1 are on. With 119 cleared too, the pair opens door 11 the next time.
        be:FLGset(117, 0)
        be:FLGset(118, 0)
        be:FLGset(119, 0)
    end
end
