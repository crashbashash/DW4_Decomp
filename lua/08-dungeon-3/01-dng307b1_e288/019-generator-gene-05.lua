-- matg04.lua
-- Runs when a player enters or leaves the area of enemy group 5: with somebody inside, takes groups 4 and 8 away and
-- starts group 5 unless flag 104 (group 5 finished) is on. When nobody is left inside, no more of group 5 come.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-04")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-08")
    if be:FLGisOn(104) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-05", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-05", 1)
end
