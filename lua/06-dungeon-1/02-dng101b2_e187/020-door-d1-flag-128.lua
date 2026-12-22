-- hit_g_dbutton1.lua
-- When the floor's button is hit for the first time, opens door 2 and lets the players pass its invisible wall. Sets
-- flag 128, so that button and door are already switched on during a later visit.
be:MDLsetDMGTurn(0)
if be:MDLgetRamNo() == 0 and be:FLGisOn(128) == 0 then
    be:sd("MODELCTRL", "g_d1door", 2, "SQ_SWON", 30)
    be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT", 45)
    be:FLGset(128, 1)
end
