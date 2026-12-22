-- off_g_dbutton2.lua
-- Runs when one of the two g_dbutton2 buttons goes off again: clears flag 122 for button 0 or flag 123 for button 1.
-- Hitting the buttons sets these flags, and door g_d2door 0 is switched on when one button is hit while the other's
-- flag is still set.
if be:MDLgetRamNo() == 0 then
    be:FLGset(122, 0)
elseif be:MDLgetRamNo() == 1 then
    be:FLGset(123, 0)
end
