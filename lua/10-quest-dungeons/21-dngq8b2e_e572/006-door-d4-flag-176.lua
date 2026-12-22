-- hit_g_dbutton1.lua
-- When button 0 is hit, opens door 0 and makes its invisible wall passable. Sets flag 176, by which the button is
-- already switched on when the stage is entered again.
if be:MDLgetRamNo() == 0 then
    be:FLGset(176, 1)
    be:sd("MODELCTRL", "g_d4door", 0, "SQ_SWON", 30)
    be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT", 45)
end
