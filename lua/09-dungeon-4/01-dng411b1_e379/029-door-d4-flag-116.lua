-- hit_g_dbutton1.lua
-- Runs when the door button is hit: the first hit on button 0 opens doors 3 and 4 and removes their invisible walls.
-- Sets flag 116, which keeps the two doors open when the stage is loaded again.
be:MDLsetDMGTurn(0)
if be:MDLgetRamNo() == 0 and be:FLGisOn(116) == 0 then
    be:sd("MODELCTRL", "g_d4door", 3, "SQ_SWON", 30)
    be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT", 45)
    be:sd("MODELCTRL", "g_d4door", 4, "SQ_SWON", 30)
    be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT", 45)
    be:FLGset(116, 1)
end
