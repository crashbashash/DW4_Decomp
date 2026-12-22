-- off_g_dbutton2.lua
-- When one of the two g_dbutton2 buttons goes off, clears its variable (g_button01 or g_button02), so that it no
-- longer counts as pressed.
if be:MDLgetRamNo() == 0 then
    g_button01 = 0
elseif be:MDLgetRamNo() == 1 then
    g_button02 = 0
end
