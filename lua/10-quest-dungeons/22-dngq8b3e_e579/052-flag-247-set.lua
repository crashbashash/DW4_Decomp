-- ded_g_d4bkwall.lua
-- Runs when a breakable wall (g_d4bkwall) is destroyed. For wall 0 it sets flag 247, so that the wall is not put up
-- again when the stage starts, and makes g_dcap object 0 play its damage sequence.
if be:MDLgetRamNo() == 0 then
    be:FLGset(247, 1)
    be:sd("MODELCTRL", "g_dcap", 0, "SQ_DDMG")
end
