-- matg07.lua
-- Runs when a player enters or leaves the area of enemy group 8: with somebody inside, takes groups 5, 6 and 9 away
-- and starts group 8 unless flag 107 (group 8 finished) is on. When nobody is left inside, no more of group 8 come.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-05")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-06")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-09")
    if be:FLGisOn(107) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-08", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-08", 1)
end
