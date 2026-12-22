-- hit_g_dbutton1.lua
-- When button 1 is hit for the first time, opens door 2 and removes the invisible wall in it. Sets flag 124, so that
-- the door is already open when the stage is loaded again.
be:MDLsetDMGTurn(0)
if be:MDLgetRamNo() == 0 and be:FLGisOn(124) == 0 then
    be:sd("MODELCTRL", "g_d3door", 2, "SQ_SWON", 30)
    be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT", 45)
    be:FLGset(124, 1)
end
