-- ded_g_dscrap.lua
-- Runs when one of the four scrap objects (g_dscrap) is destroyed: sets the flag of that copy, 156 to 159, so that it
-- is not put into the stage again on the next visit.
if be:MDLgetRamNo() == 0 then
    be:FLGset(156, 1)
elseif be:MDLgetRamNo() == 1 then
    be:FLGset(157, 1)
elseif be:MDLgetRamNo() == 2 then
    be:FLGset(158, 1)
elseif be:MDLgetRamNo() == 3 then
    be:FLGset(159, 1)
end
