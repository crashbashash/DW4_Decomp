-- matg10.lua
-- Starts enemy group 10 when a player is in the area, provided that the button which first calls the group was hit
-- (flag 203) and the group is not yet finished (flag 184).
if be:MATisPlayer() == 1 and be:FLGisOn(203) == 1 and be:FLGisOn(184) == 0 then
    be:sd("GENERATER", nil, -1, "START", "GENE-10")
end
