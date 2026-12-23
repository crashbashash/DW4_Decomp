-- matg07.lua
-- Runs when a player enters or leaves the area of enemy group 7, the room with the four floor buttons. Until that
-- group is beaten (flag 106), it starts once all players are in and door 7 shuts behind them; after the buttons are
-- solved (flag 140), one player is enough and the door is left alone. Enemy groups 5, 11 and 14 are taken away
-- meanwhile.

-- Flag 106: group 7 is finished; gene07.lua sets it and opens door 7 again.
if be:MATisAllPlayer() == 1 and be:FLGisOn(106) ~= 1 then
    be:sd("GENERATER", nil, -1, "START", "GENE-07", 1)
    -- Flag 140: all four buttons were pressed, which opened doors 8 and 10. g_door08 keeps door 7 from being shut
    -- twice in one visit.
    if be:FLGisOn(140) ~= 1 and g_door08 ~= 1 then
        be:sd("MODELCTRL", "g_d4door", 7, "SQ_SWOF")
        be:sd("HITLANDMODEL", "doorwall08", 0, "ONHIT")
        g_door08 = 1
    end
end
if be:MATisPlayer() == 1 then
    -- The living enemies of these groups vanish and count as still to come, so their own areas can start them again.
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-05")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-11")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-14")
    -- Buttons solved but group 7 not beaten: it starts for a single player too, and door 7 stays as it is.
    if be:FLGisOn(140) == 1 and be:FLGisOn(106) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-07", 1)
    end
else
    -- Nobody is left in the area: group 7 makes no more enemies.
    be:sd("GENERATER", nil, -1, "STOP", "GENE-07", 1)
end
