-- matg07.lua
-- Starts enemy group 7 when a player enters the area, as long as flag 106 (set when that group is finished) is off;
-- once the flag is on, it switches the area's script off instead.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(106) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-07")
    else
        be:MATsetRun(0)
    end
end
