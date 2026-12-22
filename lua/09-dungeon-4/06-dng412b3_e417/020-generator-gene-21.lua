-- matg21.lua
-- When a player is in the area, takes away enemy group 17 and starts group 21, unless flag 120 (group 21 finished) is
-- on, so that a beaten group does not come again.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-17")
    if be:FLGisOn(120) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-21", 1)
    end
end
