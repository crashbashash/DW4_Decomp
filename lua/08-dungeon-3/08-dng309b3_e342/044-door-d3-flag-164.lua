-- gene08.lua
-- When enemy group 8 is finished, opens door 4 and removes the invisible wall in it. Sets flag 164, which keeps the
-- group from coming again and shows the door already open when the stage is next loaded.
be:sd("MODELCTRL", "g_d3door", 4, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT", 45)
be:FLGset(164, 1)
