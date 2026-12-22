-- matt01.lua
-- Opens door 5 and takes away its invisible wall when a player enters the area, unless the variable g_door06 says
-- that it is open already. The stage's start opens this door, too, and sets the variable.
if be:MATisPlayer() == 1 and g_door06 ~= 1 then
    be:sd("MODELCTRL", "g_d2door", 5, "SQ_SWON")
    be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT", 15)
    g_door06 = 1
end
