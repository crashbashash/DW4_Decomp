-- matg04.lua
-- While a player is in the area, starts enemy group 4 as long as flag 214 (set when that group is finished) is off;
-- once it is on, switches the area off. When nobody is left in the area, no more of the group come.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(214) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-04")
    else
        be:MATsetRun(0)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-04")
end
