-- hit_g_dbutton1.lua
-- Runs when one of the two door buttons is hit: button 0 opens door 1 and sets flag 113, button 1 opens door 3 and
-- sets flag 114. Each works only while its flag is off, and the invisible wall in the doorway becomes passable.
be:MDLsetDMGTurn(0)
if be:MDLgetRamNo() == 0 and be:FLGisOn(113) == 0 then
    be:sd("MODELCTRL", "g_d1door", 1, "SQ_SWON", 30)
    be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT", 45)
    be:FLGset(113, 1)
elseif be:MDLgetRamNo() == 1 and be:FLGisOn(114) == 0 then
    be:sd("MODELCTRL", "g_d1door", 3, "SQ_SWON", 30)
    be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT", 45)
    be:FLGset(114, 1)
end
