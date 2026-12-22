-- matg09.lua
-- When a player is in the area, takes away enemy groups 8 and 15 and starts group 9, unless flag 108 (group 9
-- finished) is on, so that a beaten group does not come again.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-08")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-15")
    if be:FLGisOn(108) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-09", 1)
    end
end
