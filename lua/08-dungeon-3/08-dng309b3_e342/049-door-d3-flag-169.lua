-- gene13.lua
-- When enemy group 13 is finished, opens door 3 and removes the invisible wall in it. Sets flag 169, which keeps the
-- group from coming again and shows the door already open when the stage is next loaded.
be:sd("MODELCTRL", "g_d3door", 3, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT", 45)
be:FLGset(169, 1)
