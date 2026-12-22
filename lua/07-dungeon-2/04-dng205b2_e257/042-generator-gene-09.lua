-- matg11.lua
-- When a player is in the area, takes enemy groups 3 and 8 away. Starts group 9 if flag 159 (box group 9 finished) is
-- on and flag 141 (group 9 finished) is still off.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-03")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-08")
    if be:FLGisOn(159) == 1 and be:FLGisOn(141) == 0 then
        be:sd("GENERATER", nil, -1, "START", "GENE-09", 1)
    end
end
