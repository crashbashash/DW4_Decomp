-- matg03.lua
-- When a player enters the area, takes enemy groups 10 and 13 away and starts group 4, or group 5 if group 4 is
-- already finished (flags 125 and 126 mark them as beaten). When the area is left, no more of them come.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-10")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-13")
    if be:FLGisOn(125) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-04", 1)
    elseif be:FLGisOn(126) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-05", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-04", 1)
    be:sd("GENERATER", nil, -1, "STOP", "GENE-05", 1)
end
