-- matg12.lua
-- Starts enemy group 12 when a player enters the area; once nobody is left there, the group sends no more enemies.
-- When flag 142 (set by gene12.lua when group 12 is finished) is on, it starts nothing and switches the area off, so
-- that this script does not run again during this stay in the stage.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(142) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-12")
    else
        be:MATsetRun(0)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-12")
end
