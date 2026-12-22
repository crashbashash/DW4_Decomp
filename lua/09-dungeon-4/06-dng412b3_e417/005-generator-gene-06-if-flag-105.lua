-- matg06.lua
-- When a player is in the area, takes away enemy group 3 and starts group 6, unless flag 105 (group 6 finished) is
-- on, so that a beaten group does not come again.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-03")
    if be:FLGisOn(105) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-06", 1)
    end
end
