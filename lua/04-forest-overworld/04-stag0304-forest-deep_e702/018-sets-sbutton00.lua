-- off_g_sbutton.lua
-- When one of the four boss gate buttons goes off again, marks it as no longer pressed, so that it does not count
-- towards opening the gate.
if be:MDLgetRamNo() == 0 then
    g_sbutton00 = 0
elseif be:MDLgetRamNo() == 1 then
    g_sbutton01 = 0
elseif be:MDLgetRamNo() == 2 then
    g_sbutton02 = 0
elseif be:MDLgetRamNo() == 3 then
    g_sbutton03 = 0
end
