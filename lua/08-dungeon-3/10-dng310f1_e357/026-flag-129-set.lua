-- hit_g_dbutton1.lua
-- When a player hits one of the two buttons, opens its door and makes the invisible wall there passable: button 0
-- opens door 2 and sets flag 129, button 1 opens door 9 and sets flag 130. The flags keep the doors open on a later
-- visit.
be:MDLsetDMGTurn(0)
if be:MDLgetRamNo() == 0 then
    be:sd("MODELCTRL", "g_dtdoor", 2, "SQ_SWON", 30)
    be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT", 45)
    be:FLGset(129, 1)
elseif be:MDLgetRamNo() == 1 then
    be:sd("MODELCTRL", "g_dtdoor", 9, "SQ_SWON", 30)
    be:sd("HITLANDMODEL", "doorwall10", 0, "OFFHIT", 45)
    be:FLGset(130, 1)
end
