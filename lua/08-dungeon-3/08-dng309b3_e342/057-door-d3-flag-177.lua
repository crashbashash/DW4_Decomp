-- gene21.lua
-- When enemy group 21 is finished, opens door 8 and makes its invisible wall passable. Sets flag 177, which keeps the
-- group from coming again and has the door already open when the stage is next loaded.
be:sd("MODELCTRL", "g_d3door", 8, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall09", 0, "OFFHIT", 45)
be:FLGset(177, 1)
