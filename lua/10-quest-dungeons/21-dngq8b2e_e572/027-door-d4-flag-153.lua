-- gene10.lua
-- When enemy group 10 is finished, opens door 7, makes its invisible wall passable and starts enemy group 11. Sets
-- flag 153, which keeps group 10 from starting again and the door open on later visits.
be:FLGset(153, 1)
be:sd("MODELCTRL", "g_d4door", 7, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall08", 0, "OFFHIT", 45)
be:sd("GENERATER", nil, -1, "START", "GENE-11")
