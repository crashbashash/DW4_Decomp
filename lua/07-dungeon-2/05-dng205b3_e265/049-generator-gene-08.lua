-- matg08.lua
-- Starts enemy group 8 when a player is in the area and lets no more come when nobody is. Flag 182, set when the
-- group is finished, keeps it from coming again.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(182) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-08")
    else
        be:MATsetRun(0)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-08")
end
