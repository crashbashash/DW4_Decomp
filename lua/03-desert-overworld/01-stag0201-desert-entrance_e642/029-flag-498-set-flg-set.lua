-- brk_g_darktower.lua
-- When the dark tower breaks, stops enemy group 45 from sending more enemies and sets flag 498, which keeps the tower
-- from being put up again when the stage is next loaded. Acts only once per visit.
if g_lFLG10 ~= 1 then
    be:sd("GENERATER", nil, -1, "STOP", "GENE-45")
    g_lFLG10 = 1
    be:FLGset(498, 1)
end
