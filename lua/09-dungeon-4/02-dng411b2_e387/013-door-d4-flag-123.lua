-- gene07.lua
-- When enemy group 7 is finished, opens door 2 and removes the invisible wall in it. Sets flag 123, which keeps the
-- group from coming again and the door open on later visits.
be:sd("MODELCTRL", "g_d4door", 2, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT", 45)
be:FLGset(123, 1)
