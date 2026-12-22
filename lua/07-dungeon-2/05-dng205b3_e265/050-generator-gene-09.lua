-- matg09.lua
-- Starts enemy group 9 when a player is in the area. Flag 183, set when the group is finished, keeps it from coming
-- again.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(183) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-09")
    else
        be:MATsetRun(0)
    end
end
