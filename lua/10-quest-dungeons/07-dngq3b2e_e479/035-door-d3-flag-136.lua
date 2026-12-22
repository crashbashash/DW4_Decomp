-- hit_g_dbutton1.lua
-- When the button is hit for the first time, opens door 1, takes away its invisible wall and sets flag 136, which
-- keeps the button switched on when the stage is entered again.
be:MDLsetDMGTurn(0)
if be:FLGisOn(136) ~= 1 then
    be:sd("MODELCTRL", "g_d3door", 1, "SQ_SWON", 30)
    be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT", 45)
    be:FLGset(136, 1)
end
