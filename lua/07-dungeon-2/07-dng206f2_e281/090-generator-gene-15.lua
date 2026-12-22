-- matg15.lua
-- When a player enters or leaves this area while somebody is in it, takes away enemy groups 13, 17 and 22 and starts
-- group 15, unless flag 146 (set when group 15 is finished) is on, so that a beaten group does not come again.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-13")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-17")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-22")
    if be:FLGisOn(146) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-15", 1)
    end
end
