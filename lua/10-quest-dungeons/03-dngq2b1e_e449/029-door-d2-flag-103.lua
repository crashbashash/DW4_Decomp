-- gene04.lua
-- Runs when enemy group 4 is finished: opens door 2 and lifts the invisible wall in it. Sets flag 103 (a flag of this
-- stage), so that the group does not come again and the door is open when the stage is next set up.
be:sd("MODELCTRL", "g_d2door", 2, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT", 45)
be:FLGset(103, 1)
