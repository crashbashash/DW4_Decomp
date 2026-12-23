-- gene08.lua
-- When enemy group 8 is finished, opens door 3 and shortly afterwards makes its invisible wall passable, and starts
-- enemy group 9. It also removes the five g_dcap objects, flat lids that hide a part of the floor plan; trans.lua
-- puts them back when the players move to another block.
local local_0
be:sd("MODELCTRL", "g_d4door", 3, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT", 45)
be:sd("GENERATER", nil, -1, "START", "GENE-09")
-- Flag 113: group 9 was started. By it trans.lua knows to take that group away and reset it.
be:FLGset(113, 1)
-- SQ_DDMG makes the lids vanish; breaking the wall g_d4bkwall does the same.
for ramNo = 0, 4 do
    be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
end
-- Flag 104: the lids are gone. The broken wall then leaves them alone, and trans.lua creates them again.
be:FLGset(104, 1)
