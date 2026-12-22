-- matg01.lua
-- Starts enemy group 1 when a player enters the area, unless flag 120 is set; that flag is set when group 1 is
-- finished, so the group does not come again.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(120) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-01")
    else
        be:MATsetRun(0)
    end
end
