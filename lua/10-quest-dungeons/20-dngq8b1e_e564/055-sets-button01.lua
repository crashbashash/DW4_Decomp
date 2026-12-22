-- off_g_dbutton2.lua
-- Runs when one of the four buttons g_dbutton2 goes off, and sets the variable that marks this button as on back to 0
-- (g_button01 to g_button04, by the copy's number).
if be:MDLgetRamNo() == 0 then
    g_button01 = 0
elseif be:MDLgetRamNo() == 1 then
    g_button02 = 0
elseif be:MDLgetRamNo() == 2 then
    g_button03 = 0
elseif be:MDLgetRamNo() == 3 then
    g_button04 = 0
end
