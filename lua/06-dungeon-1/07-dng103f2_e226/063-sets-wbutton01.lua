-- off_g_dwbutton2.lua
-- Runs when one of the two g_dwbutton2 buttons goes off, and clears the variable that remembers that button as
-- pressed: g_wbutton01 for button 0, g_wbutton02 for button 1.
if be:MDLgetRamNo() == 0 then
    g_wbutton01 = 0
elseif be:MDLgetRamNo() == 1 then
    g_wbutton02 = 0
end
