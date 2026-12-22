-- off_g_dbutton2.lua
-- When one of the four floor buttons (g_dbutton2) goes off, clears the global variable that belongs to that button,
-- g_button01 to g_button04.
if be:MDLgetRamNo() == 0 then
    g_button01 = 0
elseif be:MDLgetRamNo() == 1 then
    g_button02 = 0
elseif be:MDLgetRamNo() == 2 then
    g_button03 = 0
elseif be:MDLgetRamNo() == 3 then
    g_button04 = 0
end
