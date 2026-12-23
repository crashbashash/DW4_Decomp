-- off_g_dwbutton2.lua
-- Runs when one of the two g_dwbutton2 buttons goes off again (SQ_SWOF): notes in g_wbutton01 (button 0) or
-- g_wbutton02 (button 1) that it is off. The two buttons open door 4 only if both are on at once; a button hit alone
-- goes off again, so the second must be hit while the first is still on.
if be:MDLgetRamNo() == 0 then
    g_wbutton01 = 0
elseif be:MDLgetRamNo() == 1 then
    g_wbutton02 = 0
end
