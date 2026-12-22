-- matg09.lua
-- Starts enemy group 11 when a player enters the area, unless flag 143 (group 11 finished) is on; when the area is
-- left, no more of them come.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(143) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-11")
    else
        be:MATsetRun(0)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-11")
end
