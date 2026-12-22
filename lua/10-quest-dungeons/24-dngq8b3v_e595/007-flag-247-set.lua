-- ded_g_d4bkwall.lua
-- When breakable wall 0 is destroyed, sets flag 247, so that the wall is not put up again when the stage starts, and
-- plays a damage sequence on number 0 of the g_dcap objects.
if be:MDLgetRamNo() == 0 then
    be:FLGset(247, 1)
    be:sd("MODELCTRL", "g_dcap", 0, "SQ_DDMG")
end
