-- matg13.lua
-- When a player enters the area of enemy group 13, withdraws groups 9 and 11 and starts group 13 unless flag 146 (set
-- once group 13 is finished) is on. When nobody is in the area, no more of group 13 come.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-09")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-11")
    if be:FLGisOn(146) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-13", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-13", 1)
end
