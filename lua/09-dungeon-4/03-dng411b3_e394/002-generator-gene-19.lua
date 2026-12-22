-- matg19.lua
-- When a player enters the area, takes away enemy groups 7, 14 and 21 and starts group 19, unless flag 152 (set when
-- group 19 is finished) is on. Leaving the area does not stop group 19.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-07")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-14")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-21")
    if be:FLGisOn(152) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-19", 1)
    end
end
