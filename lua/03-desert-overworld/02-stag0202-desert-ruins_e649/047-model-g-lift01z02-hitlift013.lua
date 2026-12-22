-- gene70.lua
-- When enemy group 70 is finished, switches on lift 3 and, two seconds later, removes the invisible wall that belongs
-- to it.
be:sd("MODELCTRL", "g_lift01z02", 3, "SQ_SWON")
be:sd("HITLANDMODEL", "hitlift013", 0, "OFFHIT", 120)
