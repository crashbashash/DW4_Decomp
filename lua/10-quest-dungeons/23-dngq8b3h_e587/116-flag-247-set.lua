-- ded_g_d4bkwall.lua
-- When copy 0 of the breakable wall g_d4bkwall is destroyed, sets flag 247, so that the wall is not put up again at
-- the next stage start, and plays the damage sequence SQ_DDMG on g_dcap object 0.
if be:MDLgetRamNo() == 0 then
    be:FLGset(247, 1)
    be:sd("MODELCTRL", "g_dcap", 0, "SQ_DDMG")
end
