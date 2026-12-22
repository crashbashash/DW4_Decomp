-- matg08.lua
-- When a player is in the area, takes enemy groups 3 and 6 away and starts group 9, unless flag 108 (group 9
-- finished) is set. With nobody there, no more of group 9 come.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-03")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-06")
    if be:FLGisOn(108) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-09", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-09", 1)
end
