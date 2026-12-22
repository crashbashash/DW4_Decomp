-- matg04.lua
-- Starts enemy group 4 when a player is in the area, unless flag 103 (set when group 4 is finished) is on; then it
-- calls MATsetRun(0) for the area instead. When nobody is left in it, no more of the group come.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(103) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-04")
    else
        be:MATsetRun(0)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-04")
end
