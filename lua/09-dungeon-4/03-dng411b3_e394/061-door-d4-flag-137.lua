-- gene04.lua
-- When enemy group 4 is finished, opens door 0 and makes the g_dcap objects 21 to 32, flat lids over squares of the
-- floor plan, break up and vanish as the door opens. Sets flag 137 (group 4 finished): the group is not started
-- again, and on later visits door 0 is already open and the lids are not put there.
local local_0
be:sd("MODELCTRL", "g_d4door", 0, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT", 45)
be:FLGset(137, 1)
for i = 21, 32 do
    be:sd("MODELCTRL", "g_dcap", i, "SQ_DDMG", 30)
end
