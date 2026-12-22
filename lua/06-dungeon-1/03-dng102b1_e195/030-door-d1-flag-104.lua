-- gene05.lua
-- Runs when enemy group 5 is finished: opens door 2 and makes the invisible wall in its doorway passable. Sets flag
-- 104, which keeps the door open and the group from starting again.
be:sd("MODELCTRL", "g_d1door", 2, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT", 45)
be:FLGset(104, 1)
