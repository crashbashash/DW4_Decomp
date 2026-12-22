-- matg10.lua
-- Starts enemy group 10 when a player enters the area and stops it making more when nobody is left inside. Once flag
-- 129 (set when the group is finished) is on, the area switches itself off instead.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(129) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-10")
    else
        be:MATsetRun(0)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-10")
end
