-- matg14.lua
-- When a player enters the area of enemy group 14, withdraws groups 6 and 9 and starts group 14 unless flag 147 (set
-- once group 14 is finished) is on. When nobody is in the area, no more of group 14 come.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-06")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-09")
    if be:FLGisOn(147) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-14", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-14", 1)
end
