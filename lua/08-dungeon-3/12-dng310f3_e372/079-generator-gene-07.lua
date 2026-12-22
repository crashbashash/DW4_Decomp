-- matg07.lua
-- When a player enters the area, takes away the living enemies of groups 6 and 10 and starts enemy group 7, unless
-- flag 155 (set when group 7 is finished) is on. When nobody is in the area any more, no more enemies of group 7
-- come.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-06")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-10")
    if be:FLGisOn(155) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-07", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-07", 1)
end
