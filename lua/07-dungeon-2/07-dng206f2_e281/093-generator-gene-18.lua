-- matg18.lua
-- While a player is in this area, takes away enemy groups 14 and 23 and starts group 18, unless flag 149 (set when
-- group 18 is finished) is on. When nobody is left in the area, group 18 sends no more enemies.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-14")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-23")
    if be:FLGisOn(149) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-18", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-18", 1)
end
