-- off_g_dwbutton2.lua
-- Runs when one of the two wall buttons goes off: clears that button's flag (117 for button 0, 118 for button 1) and
-- sets flag 119.
if be:MDLgetRamNo() == 0 then
    be:FLGset(117, 0)
    be:FLGset(119, 1)
elseif be:MDLgetRamNo() == 1 then
    be:FLGset(118, 0)
    be:FLGset(119, 1)
end
