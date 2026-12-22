-- ded_g_dscrap.lua
-- When one of the two g_dscrap objects is destroyed, sets flag 207 for copy 0 or flag 208 for copy 1, so that it is
-- not put into the stage again on the next visit.
if be:MDLgetRamNo() == 0 then
    be:FLGset(207, 1)
elseif be:MDLgetRamNo() == 1 then
    be:FLGset(208, 1)
end
