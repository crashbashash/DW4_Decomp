-- matg03.lua
-- Starts enemy group 3 when a player enters the area, as long as flag 102 (set when that group is finished) is off;
-- once the flag is on, it switches the area's script off instead.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(102) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-03")
    else
        be:MATsetRun(0)
    end
end
