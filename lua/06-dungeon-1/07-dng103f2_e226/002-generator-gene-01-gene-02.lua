-- matg01.lua
-- When a player enters this area, takes away enemy group 12 and starts group 1, and group 2 if a player has already
-- been in the area of matg09.lua. Finished groups (flags 123 and 124) do not come again. When nobody is left in the
-- area, groups 1 and 2 make no more enemies.
if be:MATisPlayer() == 1 then
    -- Group 12 belongs to the area of matg11.lua. Its living enemies vanish and count as still to come, so it can go
    -- on later.
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-12")
    -- Flag 123: group 1 is finished (set by gene01.lua).
    if be:FLGisOn(123) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-01", 1)
    end
    -- Flag 124: group 2 is finished (set by gene02.lua). g_matg09 is set by matg09.lua when a player enters its area,
    -- and is lost when the stage is left.
    if be:FLGisOn(124) ~= 1 and g_matg09 == 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-02", 1)
    end
else
    -- Nobody is in the area any more: no new enemies, but those already there stay.
    be:sd("GENERATER", nil, -1, "STOP", "GENE-01", 1)
    be:sd("GENERATER", nil, -1, "STOP", "GENE-02", 1)
end
