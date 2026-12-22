-- gene07.lua
-- When enemy group 7 is finished, opens breaking gate 0 again and switches on the two moving passage pieces, making
-- both passable. Sets flag 43 so that the ambush at the gate does not come again and the passage stays open.
if be:FLGisOn(43) == 0 then
    be:sd("MODELCTRL", "g_breakinggatez05", 0, "SQ_SWON")
    be:sd("HITLANDMODEL", "hitbreakinggatez050", 0, "OFFHIT", 75)
    be:sd("MODELCTRL", "g_movepass02z05", 0, "SQ_SWON")
    be:sd("MODELCTRL", "g_movepass02z05", 1, "SQ_SWON")
    be:sd("HITLANDMODEL", "hitmovepass02z05", 0, "OFFHIT", 75)
    be:FLGset(43, 1)
end
