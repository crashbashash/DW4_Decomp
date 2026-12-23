-- matg11.lua
-- When a player enters the area, takes away enemy groups 1, 5 and 11, which other areas start, and starts group 12
-- and, if a player has already been in the area of matg12.lua, group 13. Groups already finished do not come again.
-- When nobody is left in the area, groups 12 and 13 make no more enemies.
if be:MATisPlayer() == 1 then
    -- The living enemies of these groups vanish and count as still to come, so their own areas can bring them back.
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-01")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-05")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-11")
    -- Flag 111: group 12 is finished.
    if be:FLGisOn(111) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-12", 1)
    end
    -- Flag 112: group 13 is finished. g_matg12 is set by matg12.lua once a player has been in that area during this
    -- stay.
    if be:FLGisOn(112) ~= 1 and g_matg12 == 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-13", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-12", 1)
    be:sd("GENERATER", nil, -1, "STOP", "GENE-13", 1)
end
