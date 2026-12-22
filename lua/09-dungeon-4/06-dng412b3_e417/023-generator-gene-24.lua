-- matg24.lua
-- When a player is in the area, takes away enemy groups 20 and 26 and starts group 24, unless flag 123 (group 24
-- finished) is on, so that a beaten group does not come again.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-20")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-26")
    if be:FLGisOn(123) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-24", 1)
    end
end
