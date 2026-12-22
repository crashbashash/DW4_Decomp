-- hit_g_dbutton1.lua
-- When button 0 is hit for the first time, opens doors 4 and 5 and removes the invisible walls in front of them. Sets
-- flag 151, so that the button works only once and is not powered on when the stage is loaded again.
be:MDLsetDMGTurn(0)
if be:MDLgetRamNo() == 0 and be:FLGisOn(151) == 0 then
    be:sd("MODELCTRL", "g_dtdoor", 4, "SQ_SWON", 30)
    be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT", 45)
    be:sd("MODELCTRL", "g_dtdoor", 5, "SQ_SWON", 30)
    be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT", 45)
    be:FLGset(151, 1)
end
