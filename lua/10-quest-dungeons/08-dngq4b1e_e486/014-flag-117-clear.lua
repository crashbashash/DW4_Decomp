-- off_g_dwbutton2.lua
-- When one of the two g_dwbutton2 buttons goes off, clears its flag (117 for button 0, 118 for button 1) and sets
-- flag 119, which the scripts of these buttons check.
if be:MDLgetRamNo() == 0 then
    be:FLGset(117, 0)
    be:FLGset(119, 1)
elseif be:MDLgetRamNo() == 1 then
    be:FLGset(118, 0)
    be:FLGset(119, 1)
end
