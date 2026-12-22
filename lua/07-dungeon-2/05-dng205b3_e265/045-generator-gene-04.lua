-- matg04.lua
-- Starts enemy group 4 when a player is in the area and lets no more come when nobody is. Flag 178, set when the
-- group is finished, keeps it from coming again.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(178) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-04")
    else
        be:MATsetRun(0)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-04")
end
