-- matg06.lua
-- When a player enters the area, takes enemy groups 2 and 8 away and starts group 6, unless flag 149 shows that it is
-- finished. When nobody is in the area any more, no more enemies of group 6 come.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-02")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-08")
    if be:FLGisOn(149) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-06", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-06", 1)
end
