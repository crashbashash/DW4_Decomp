-- matg09.lua
-- When a player is in the area, takes enemy groups 3, 4, 6, 7 and 8 away and starts groups 9 and 10, each unless its
-- flag (122, 123) shows it was finished. When nobody is left, both groups make no more enemies.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-03")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-04")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-06")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-07")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-08")
    if be:FLGisOn(122) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-09", 1)
    end
    if be:FLGisOn(123) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-10", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-09", 1)
    be:sd("GENERATER", nil, -1, "STOP", "GENE-10", 1)
end
