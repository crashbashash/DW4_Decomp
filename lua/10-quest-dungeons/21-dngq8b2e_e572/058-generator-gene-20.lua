-- matg19.lua
-- When a player enters the area, takes away enemy group 19 and starts group 20, unless flag 163 (set when group 20 is
-- finished) shows that it was already beaten.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-19")
    if be:FLGisOn(163) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-20", 1)
    end
end
