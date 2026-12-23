-- off_g_darktower.lua
-- Called by the Dark Tower's sequence SQ_SWOF. matd05.lua switches the tower off when no player is left in the area
-- around it; enemy group 45, the tower's own, then makes no more enemies. If g_lFLG10 is 1 nothing happens; what that
-- variable stands for is not known.
if g_lFLG10 ~= 1 then
    be:sd("GENERATER", nil, -1, "STOP", "GENE-45")
end
