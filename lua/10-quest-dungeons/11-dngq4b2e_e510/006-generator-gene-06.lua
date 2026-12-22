-- matg06.lua
-- When a player enters the area, takes enemy groups 9 and 10 away and starts group 6, as long as flag 125 (group 6
-- finished) and flag 137 (dark tower destroyed) are both off. When nobody is left in the area, group 6 makes no more
-- enemies.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-09")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-10")
    if be:FLGisOn(125) ~= 1 and be:FLGisOn(137) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-06", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-06", 1)
end
