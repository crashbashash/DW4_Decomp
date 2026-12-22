-- matg01.lua
-- Starts enemy group 1 when a player is in the area and stops it making more when nobody is. Flag 163, set when the
-- group is finished, keeps it from coming again.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(163) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-01")
    else
        be:MATsetRun(0)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-01")
end
