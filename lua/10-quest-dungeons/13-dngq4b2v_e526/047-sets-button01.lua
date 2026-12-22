-- off_g_dbutton2.lua
-- Runs when one of the two g_dbutton2 buttons goes off again: sets that button's variable (g_button01 or g_button02)
-- back to 0, so it no longer counts as pressed.
if be:MDLgetRamNo() == 0 then
    g_button01 = 0
elseif be:MDLgetRamNo() == 1 then
    g_button02 = 0
end
