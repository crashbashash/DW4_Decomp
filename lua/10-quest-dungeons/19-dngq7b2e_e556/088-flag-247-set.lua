-- ded_g_dcellwall.lua
-- When copy 0 of the wall g_dcellwall is destroyed, sets flag 247 so that the wall is not placed again at the next
-- start of the stage.
if be:MDLgetRamNo() == 0 then
    be:FLGset(247, 1)
end
