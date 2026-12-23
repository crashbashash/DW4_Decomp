-- off_g_dwbutton2.lua
-- Called by the sequence with which one of the two wall buttons goes off. Clears the button's flag (117 for button 0,
-- 118 for button 1: it is on) and sets flag 119 (a button has gone off again). While 119 is on, hitting both buttons
-- opens door 10 instead of door 11 and they no longer go off after a time (120 frames with one player, 15 with
-- several); matg07.lua clears it.
if be:MDLgetRamNo() == 0 then
    be:FLGset(117, 0)
    be:FLGset(119, 1)
elseif be:MDLgetRamNo() == 1 then
    be:FLGset(118, 0)
    be:FLGset(119, 1)
end
