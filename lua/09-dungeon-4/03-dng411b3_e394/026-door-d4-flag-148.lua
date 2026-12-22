-- gene15.lua
-- When enemy group 15 is finished, opens door 9 and removes the invisible wall in it. Sets flag 148, so that the
-- group does not come again and the door is already open when the stage is next loaded.
be:sd("MODELCTRL", "g_d4door", 9, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall10", 0, "OFFHIT", 45)
be:FLGset(148, 1)
