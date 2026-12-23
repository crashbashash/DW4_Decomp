-- ded_g_d4bkwall.lua
-- Called by the breakable wall's sequence SQ_DDMG, when the wall has been destroyed. Takes away g_dcap objects 0 and
-- 1, the flat lids that hid the floor behind it, and sets flag 133, so that start.lua puts neither the wall nor these
-- lids there on the next visit.
local local_0
be:FLGset(133, 1)
for ramNo = 0, 1 do
    -- SQ_DDMG is the end of a model: the lid goes and does not come back. Each lid covers one square of the floor
    -- plan.
    be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
end
