-- gene23.lua
-- Runs when enemy group 23 is finished: opens door 6, removes its invisible wall and sets flag 233, which keeps the
-- door open and the group from coming again.
be:sd("MODELCTRL", "g_d3door", 6, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall07", 0, "OFFHIT", 45)
be:FLGset(233, 1)
