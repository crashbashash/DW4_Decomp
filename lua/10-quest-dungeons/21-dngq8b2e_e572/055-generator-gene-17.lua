-- matg16.lua
-- When a player enters the area, starts enemy group 17, unless flag 160 shows that it is already finished. When
-- nobody is in the area any more, no more of its enemies come.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(160) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-17")
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-17")
end
