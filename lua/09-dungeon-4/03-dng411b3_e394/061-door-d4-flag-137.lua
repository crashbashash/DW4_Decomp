-- gene04.lua
-- When enemy group 4 is finished, opens door 0 and plays SQ_DDMG on the g_dcap objects 21 to 32. Sets flag 137, so
-- that the group is not started again and door 0 is already open on later visits.
local local_0
be:sd("MODELCTRL", "g_d4door", 0, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT", 45)
be:FLGset(137, 1)
for i = 21, 32 do
    be:sd("MODELCTRL", "g_dcap", i, "SQ_DDMG", 30)
end
