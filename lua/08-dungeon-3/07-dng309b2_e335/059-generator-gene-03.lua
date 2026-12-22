-- matg04.lua
-- When a player is in the area, takes away the living enemies of group 7 and starts enemy group 3, unless flag 129
-- (set when group 3 is finished) is on. When nobody is left in the area, no more enemies of group 3 come.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-07")
    if be:FLGisOn(129) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-03", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-03", 1)
end
