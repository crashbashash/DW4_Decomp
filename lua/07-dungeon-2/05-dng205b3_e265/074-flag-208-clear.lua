-- off_g_dwbutton2.lua
-- Runs when one of the two g_dwbutton2 switches goes off: clears flag 208 for switch 0 or flag 209 for switch 1. Both
-- flags have to be on for these switches to open door 7.
if be:MDLgetRamNo() == 0 then
    be:FLGset(208, 0)
elseif be:MDLgetRamNo() == 1 then
    be:FLGset(209, 0)
end
