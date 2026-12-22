-- gene64.lua
-- When enemy group 64 is finished, switches on lift 1 and, two seconds later, removes the invisible wall that belongs
-- to it.
be:sd("MODELCTRL", "g_lift01z02", 1, "SQ_SWON")
be:sd("HITLANDMODEL", "hitlift011", 0, "OFFHIT", 120)
