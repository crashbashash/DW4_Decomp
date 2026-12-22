-- gene03.lua
-- Runs when enemy group 3 is finished: opens door 0, removes its invisible wall and sets flag 102, which keeps the
-- door open and the group from coming again.
be:sd("MODELCTRL", "g_d1door", 0, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT", 45)
be:FLGset(102, 1)
