-- matg01.lua
-- While a player is in the area, starts enemy group 1 unless flag 211 (set when that group is finished) is on, and
-- takes groups 3 and 6 away. When nobody is left in the area, no more of group 1 come.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-03")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-06")
    if be:FLGisOn(211) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-01", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-01", 1)
end
