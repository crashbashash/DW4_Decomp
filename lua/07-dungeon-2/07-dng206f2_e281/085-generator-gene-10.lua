-- matg10.lua
-- When a player enters or leaves this area while somebody is in it, takes away enemy groups 7, 9, 12 and 13 and
-- starts group 10, unless flag 141 (set when group 10 is finished) is on, so that a beaten group does not come again.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-07")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-09")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-12")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-13")
    if be:FLGisOn(141) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-10", 1)
    end
end
