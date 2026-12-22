-- gene12.lua
-- When enemy group 12 is finished, opens door 12 and removes the invisible wall in it. It also sets flag 198, which
-- keeps the group from coming again and lets the stage's start script show the door already open.
be:FLGset(198, 1)
be:sd("MODELCTRL", "g_d4door", 12, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall13", 0, "OFFHIT", 45)
