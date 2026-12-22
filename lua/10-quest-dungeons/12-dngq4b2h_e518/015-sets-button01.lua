-- off_g_dbutton2.lua
-- Runs when one of the two floor buttons (g_dbutton2) goes off, and sets that button's variable, g_button01 or
-- g_button02, back to 0.
if be:MDLgetRamNo() == 0 then
    g_button01 = 0
elseif be:MDLgetRamNo() == 1 then
    g_button02 = 0
end
