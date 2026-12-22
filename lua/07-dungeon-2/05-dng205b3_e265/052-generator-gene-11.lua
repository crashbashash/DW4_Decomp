-- matg11.lua
-- Starts enemy group 11 when a player is in the area. Flag 185, set when the group is finished, keeps it from coming
-- again.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(185) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-11")
    else
        be:MATsetRun(0)
    end
end
