-- matg08.lua
-- When a player enters the area, takes enemy groups 4 and 12 away and starts group 8, unless flag 263 is on. That
-- flag is set when group 8 is finished, so it does not come again.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-04")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-12")
    if be:FLGisOn(263) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-08", 1)
    end
end
