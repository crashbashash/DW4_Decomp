-- gene17.lua
-- When enemy group 17 is finished, opens door 12 and takes its invisible wall away. Sets flag 116, which keeps the
-- door from being shut again when players enter the group's area.
be:FLGset(116, 1)
be:sd("MODELCTRL", "g_d4door", 12, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall13", 0, "OFFHIT", 45)
