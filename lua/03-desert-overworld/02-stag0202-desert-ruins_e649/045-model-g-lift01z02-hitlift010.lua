-- gene62.lua
-- When enemy group 62 is finished, switches on lift 0 and, two seconds later, removes the invisible wall that belongs
-- to it.
be:sd("MODELCTRL", "g_lift01z02", 0, "SQ_SWON")
be:sd("HITLANDMODEL", "hitlift010", 0, "OFFHIT", 120)
