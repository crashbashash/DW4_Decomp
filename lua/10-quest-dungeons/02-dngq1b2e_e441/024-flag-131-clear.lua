-- off_g_dwbutton2.lua
-- Runs when one of the two g_dwbutton2 buttons goes off, and clears its flag: 131 for button 0, 132 for button 1.
-- Both were switched on when Mammos was beaten.
if be:MDLgetRamNo() == 0 then
    be:FLGset(131, 0)
elseif be:MDLgetRamNo() == 1 then
    be:FLGset(132, 0)
end
