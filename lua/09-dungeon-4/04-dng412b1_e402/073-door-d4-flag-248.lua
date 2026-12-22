-- hit_g_dbutton1.lua
-- Runs when the button is hit: opens door 6, makes its invisible wall passable and sets flag 248, by which the
-- stage's setup shows the button pressed and the door open from then on.
be:MDLsetDMGTurn(0)
if be:MDLgetRamNo() == 0 then
    be:sd("MODELCTRL", "g_d4door", 6, "SQ_SWON", 30)
    be:sd("HITLANDMODEL", "doorwall07", 0, "OFFHIT", 45)
    be:FLGset(248, 1)
end
