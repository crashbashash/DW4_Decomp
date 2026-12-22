-- gene23.lua
-- When enemy group 23 is finished, opens door 11 and makes its invisible wall passable. Sets flag 122, which keeps
-- the group from coming again and has the door already open when the stage is next started.
be:sd("MODELCTRL", "g_d4door", 11, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall12", 0, "OFFHIT", 45)
be:FLGset(122, 1)
