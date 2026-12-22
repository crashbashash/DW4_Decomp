-- matg02.lua
-- Starts enemy group 2 when a player is in the area and stops it making more when nobody is. Flag 188, set when the
-- group is finished, keeps it from coming again.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(188) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-02")
    end
    be:MATsetRun(0)
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-02")
end
