-- ded_g_d4bkwall.lua
-- Runs when a breakable wall (g_d4bkwall) is destroyed. For wall 0 it sets flag 247 (wall 0 is broken) and takes away
-- g_dcap object 0, the flat lid over the floor behind it. The stage's start puts up both only while the flag is off.
-- Other copies of the wall leave no mark.
if be:MDLgetRamNo() == 0 then
    be:FLGset(247, 1)
    be:sd("MODELCTRL", "g_dcap", 0, "SQ_DDMG")
end
