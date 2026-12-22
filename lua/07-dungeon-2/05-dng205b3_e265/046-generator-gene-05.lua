-- matg05.lua
-- Starts enemy group 5 when a player is in the area. Flag 179, set when the group is finished, keeps it from coming
-- again.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(179) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-05")
    else
        be:MATsetRun(0)
    end
end
