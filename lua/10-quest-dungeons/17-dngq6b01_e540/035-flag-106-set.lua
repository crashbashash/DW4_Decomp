-- matg02.lua
-- When a player enters the area, starts enemy group 2 and sets flag 106 (group 2 has been started). Leaving the area
-- does not stop the group.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "START", "GENE-02")
    be:FLGset(106, 1)
end
