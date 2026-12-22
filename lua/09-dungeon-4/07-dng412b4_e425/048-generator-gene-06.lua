-- matg06.lua
-- Starts enemy group 6 when a player is in the area and stops it making more when nobody is. Flag 168, set when the
-- group is finished, keeps it from coming again.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(168) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-06")
    else
        be:MATsetRun(0)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-06")
end
