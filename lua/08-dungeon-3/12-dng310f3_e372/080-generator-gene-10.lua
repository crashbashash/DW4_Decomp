-- matg10.lua
-- Starts enemy group 10 when a player enters its area, as long as flag 158 (set when group 10 is finished; also
-- needed to power on the boss gate) is off. When nobody is in the area any more, no more enemies of the group come.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(158) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-10")
    else
        be:MATsetRun(0)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-10")
end
