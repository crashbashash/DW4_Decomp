-- pon_g_darktower.lua
-- Called by a sequence of a dark tower: starts its enemy group, 47 for tower 0 and 29 for tower 1. The variables it
-- checks first (g_lFLG10, g_lFLG11) are spelled differently from those set when a tower breaks (g_IFLG10, g_IFLG11).
if be:MDLgetRamNo() == 0 and g_lFLG10 ~= 1 then
    be:sd("GENERATER", nil, -1, "START", "GENE-47")
end
if be:MDLgetRamNo() == 1 and g_lFLG11 ~= 1 then
    be:sd("GENERATER", nil, -1, "START", "GENE-29")
end
