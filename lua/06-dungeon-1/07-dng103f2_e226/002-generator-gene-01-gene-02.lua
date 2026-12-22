-- matg01.lua
-- When players enter this area, takes away enemy group 12 and starts group 1, and group 2 if g_matg09 is set, each
-- only while its flag (123, 124) is off. When nobody is left in the area, groups 1 and 2 make no more enemies.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-12")
    if be:FLGisOn(123) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-01", 1)
    end
    if be:FLGisOn(124) ~= 1 and g_matg09 == 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-02", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-01", 1)
    be:sd("GENERATER", nil, -1, "STOP", "GENE-02", 1)
end
