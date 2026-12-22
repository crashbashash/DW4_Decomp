-- off_g_dwbutton2.lua
-- Runs when one of the two g_dwbutton2 buttons goes off again: sets the stage's variable for that button back to 0,
-- g_wbutton01 for button 0 and g_wbutton02 for button 1. No story flag is changed.
if be:MDLgetRamNo() == 0 then
    g_wbutton01 = 0
elseif be:MDLgetRamNo() == 1 then
    g_wbutton02 = 0
end
