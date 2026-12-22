-- off_g_sbutton.lua
-- When one of the four buttons goes off, marks that button as no longer pressed. All four must count as pressed at
-- the same time to switch on the tunnel and set flag 45.
if be:MDLgetRamNo() == 0 then
    g_sbutton00 = 0
elseif be:MDLgetRamNo() == 1 then
    g_sbutton01 = 0
elseif be:MDLgetRamNo() == 2 then
    g_sbutton02 = 0
elseif be:MDLgetRamNo() == 3 then
    g_sbutton03 = 0
end
