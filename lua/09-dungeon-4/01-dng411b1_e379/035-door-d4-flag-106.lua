-- gene07.lua
-- Runs when enemy group 7 is finished: opens door 5 and removes its invisible wall. Sets flag 106, so that the group
-- does not come again and the door stays open.
be:sd("MODELCTRL", "g_d4door", 5, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT", 45)
be:FLGset(106, 1)
