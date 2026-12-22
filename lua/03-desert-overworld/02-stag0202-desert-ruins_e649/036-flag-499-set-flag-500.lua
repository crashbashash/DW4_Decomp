-- brk_g_darktower.lua
-- When a dark tower breaks, stops its enemy group from making more (group 47 for tower 0, 29 for tower 1) and sets
-- flag 499 or flag 500, so that the tower is not placed again on the next visit.
if be:MDLgetRamNo() == 0 and g_IFLG10 ~= 1 then
    be:sd("GENERATER", nil, -1, "STOP", "GENE-47")
    g_IFLG10 = 1
    be:FLGset(499, 1)
end
if be:MDLgetRamNo() == 1 and g_IFLG11 ~= 1 then
    be:sd("GENERATER", nil, -1, "STOP", "GENE-29")
    g_IFLG11 = 1
    be:FLGset(500, 1)
end
