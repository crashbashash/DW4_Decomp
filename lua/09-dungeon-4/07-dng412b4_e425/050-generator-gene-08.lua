-- matg08.lua
-- Starts enemy group 8 when a player is in the area. Flag 170, set when the group is finished, keeps it from coming
-- again.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(170) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-08")
    else
        be:MATsetRun(0)
    end
end
