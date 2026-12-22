-- off_g_sbutton.lua
-- Runs when one of the four buttons goes off again and marks it as no longer pressed, so the boss gate opens only
-- while all four count as pressed together.
if be:MDLgetRamNo() == 0 then
    g_sbutton00 = 0
elseif be:MDLgetRamNo() == 1 then
    g_sbutton01 = 0
elseif be:MDLgetRamNo() == 2 then
    g_sbutton02 = 0
elseif be:MDLgetRamNo() == 3 then
    g_sbutton03 = 0
end
