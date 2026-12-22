-- matg09.lua
-- When a player enters the area, takes enemy group 8 away and starts group 9, unless flag 157 (set when group 9 is
-- finished) is on. When nobody is left in the area, no more enemies of group 9 come.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-08")
    if be:FLGisOn(157) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-09", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-09", 1)
end
