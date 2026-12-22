-- gene17.lua
-- Runs when enemy group 17 is finished: opens door 20 and removes the invisible wall in it. Sets flag 203, so that
-- the group does not come again and the door is already open when the stage is next entered.
be:FLGset(203, 1)
be:sd("MODELCTRL", "g_d4door", 20, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall21", 0, "OFFHIT", 45)
