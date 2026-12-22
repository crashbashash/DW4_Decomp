-- off_g_sbutton.lua
-- When one of the four floor buttons before the gate of Goblin Fortress goes off, marks it as not pressed; the gate
-- opens only while all four count as pressed.
if be:MDLgetRamNo() == 0 then
    g_sbutton00 = 0
elseif be:MDLgetRamNo() == 1 then
    g_sbutton01 = 0
elseif be:MDLgetRamNo() == 2 then
    g_sbutton02 = 0
elseif be:MDLgetRamNo() == 3 then
    g_sbutton03 = 0
end
