-- gene72.lua
-- When enemy group 72 is finished, switches on lift 4 and, two seconds later, removes the invisible wall that belongs
-- to it.
be:sd("MODELCTRL", "g_lift01z02", 4, "SQ_SWON")
be:sd("HITLANDMODEL", "hitlift014", 0, "OFFHIT", 120)
