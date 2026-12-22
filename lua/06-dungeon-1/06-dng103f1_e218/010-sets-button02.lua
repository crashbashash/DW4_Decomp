-- off_g_dbutton2.lua
-- Runs when one of the two g_dbutton2 buttons goes off again, and notes that this button is no longer pressed. Door 7
-- opens only if both buttons are on together, so the players must hit them in time.
if be:MDLgetRamNo() == 0 then
    g_button02 = 0
elseif be:MDLgetRamNo() == 1 then
    g_button03 = 0
end
