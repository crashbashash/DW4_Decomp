-- matg16.lua
-- When a player is in the area, starts enemy group 17 as long as flag 227 (set when that group is finished) is off;
-- once it is on, switches the area itself off.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(227) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-17")
    else
        be:MATsetRun(0)
    end
end
