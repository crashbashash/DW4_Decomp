-- gene04.lua
-- Runs when enemy group 4 is finished: opens door 2 and its invisible wall, and sets flag 131, so that the group does
-- not come again and the door is open on later visits.
be:sd("MODELCTRL", "g_d2door", 2, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT", 45)
be:FLGset(131, 1)
