-- off_g_dwbutton2.lua
-- Runs when one of the two barrier buttons goes off again, a short time after it was hit, and clears the variable
-- that remembers it as pressed: g_wbutton01 for button 0, g_wbutton02 for button 1. The barrier reacts only when both
-- buttons are on together; hit_g_dwbutton2.lua sees to that.
if be:MDLgetRamNo() == 0 then
    g_wbutton01 = 0
elseif be:MDLgetRamNo() == 1 then
    g_wbutton02 = 0
end
