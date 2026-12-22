-- off_g_dbutton2.lua
-- Runs when one of the two g_dbutton2 buttons goes off again and clears its flag, 124 or 125, so that both buttons
-- have to be on together to open door 11.
if be:MDLgetRamNo() == 0 then
    be:FLGset(124, 0)
elseif be:MDLgetRamNo() == 1 then
    be:FLGset(125, 0)
end
