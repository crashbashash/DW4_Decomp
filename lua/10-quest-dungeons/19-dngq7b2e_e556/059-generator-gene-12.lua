-- matg12.lua
-- Starts enemy group 12 when a player is in the area and stops further ones when nobody is. Once flag 177 (set when
-- group 12 is finished) is on, the area is switched off instead.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(177) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-12")
    else
        be:MATsetRun(0)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-12")
end
