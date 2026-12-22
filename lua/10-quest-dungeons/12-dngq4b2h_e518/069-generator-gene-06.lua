-- matg06.lua
-- When a player enters the area, takes enemy groups 9 and 10 away and starts group 6, unless that group is finished
-- (flag 125) or the g_d2dktower object is destroyed (flag 137). When nobody is left in the area, group 6 stops making
-- new enemies.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-09")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-10")
    if be:FLGisOn(125) ~= 1 and be:FLGisOn(137) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-06", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-06", 1)
end
