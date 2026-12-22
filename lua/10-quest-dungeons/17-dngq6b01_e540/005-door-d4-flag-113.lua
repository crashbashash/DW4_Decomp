-- gene08.lua
-- When enemy group 8 is finished, opens door 3 with its invisible wall, starts group 9 and sets flag 113 (group 9 was
-- started). It also plays SQ_DDMG on the five g_dcap objects and sets flag 104, by which they are later put back.
local local_0
be:sd("MODELCTRL", "g_d4door", 3, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT", 45)
be:sd("GENERATER", nil, -1, "START", "GENE-09")
be:FLGset(113, 1)
for ramNo = 0, 4 do
    be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
end
be:FLGset(104, 1)
