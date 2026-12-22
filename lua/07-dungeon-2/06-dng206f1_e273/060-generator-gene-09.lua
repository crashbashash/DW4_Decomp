-- matg09.lua
-- Starts enemy group 9 while a player is in its area and stops new enemies when nobody is left there. Once flag 108
-- is on, which is set when the group is finished, the group does not come again.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(108) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-09")
    else
        be:MATsetRun(0)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-09")
end
