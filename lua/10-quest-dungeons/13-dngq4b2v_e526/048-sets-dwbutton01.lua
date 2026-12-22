-- off_g_dwbutton2.lua
-- Runs when one of the two g_dwbutton2 buttons goes off again: sets that button's variable (g_dwbutton01 or
-- g_dwbutton02) back to 0, so it no longer counts as pressed.
if be:MDLgetRamNo() == 0 then
    g_dwbutton01 = 0
elseif be:MDLgetRamNo() == 1 then
    g_dwbutton02 = 0
end
