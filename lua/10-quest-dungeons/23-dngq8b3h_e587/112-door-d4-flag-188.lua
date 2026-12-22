-- gene02.lua
-- When enemy group 2 is finished, opens door 0 and removes the invisible wall in it. Sets flag 188, which keeps the
-- group from coming again and has the door already open when the stage is next started.
be:FLGset(188, 1)
be:sd("MODELCTRL", "g_d4door", 0, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT", 45)
