-- matg13.lua
-- When a player enters this area, takes away enemy group 15 and starts group 14, unless flag 136 shows it was already
-- finished. When nobody is left in the area, group 14 sends no more enemies.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-15")
    if be:FLGisOn(136) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-14", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-14", 1)
end
