-- off_g_dbutton2.lua
-- Runs when one of the floor buttons used with several players goes off again, and clears the flag of that button
-- (160 to 163 for buttons 0 to 3), so that it no longer counts as pressed for door 6.
if be:MDLgetRamNo() == 0 then
    be:FLGset(160, 0)
elseif be:MDLgetRamNo() == 1 then
    be:FLGset(161, 0)
elseif be:MDLgetRamNo() == 2 then
    be:FLGset(162, 0)
elseif be:MDLgetRamNo() == 3 then
    be:FLGset(163, 0)
end
