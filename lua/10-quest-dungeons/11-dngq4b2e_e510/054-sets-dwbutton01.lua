-- off_g_dwbutton2.lua
-- When one of the two wall buttons goes off, clears its variable (g_dwbutton01 or g_dwbutton02), so that it no longer
-- counts as pressed for opening door 8.
if be:MDLgetRamNo() == 0 then
    g_dwbutton01 = 0
elseif be:MDLgetRamNo() == 1 then
    g_dwbutton02 = 0
end
