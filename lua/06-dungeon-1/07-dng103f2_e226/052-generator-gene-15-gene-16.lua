-- matg14.lua
-- When a player enters this area, takes away enemy group 13 and starts group 15, or group 16 if 15 is already
-- finished (flag 137) and 16 is not (flag 138). With nobody inside, both groups send no more enemies.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-13")
    if be:FLGisOn(137) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-15", 1)
    elseif be:FLGisOn(138) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-16", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-15", 1)
    be:sd("GENERATER", nil, -1, "STOP", "GENE-16", 1)
end
