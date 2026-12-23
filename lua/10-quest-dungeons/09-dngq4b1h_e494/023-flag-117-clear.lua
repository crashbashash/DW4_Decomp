-- off_g_dwbutton2.lua
-- Called by the sequence SQ_SWOF of a g_dwbutton2 button when it goes off: clears that button's own flag (117 for
-- button 0, 118 for button 1) and sets flag 119. From then on, both buttons on together open door 10 instead of door
-- 11, and a hit no longer makes them go off again after 120 frames (15 with several players). The area of enemy group
-- 7 clears all three flags.
if be:MDLgetRamNo() == 0 then
    be:FLGset(117, 0)
    be:FLGset(119, 1)
elseif be:MDLgetRamNo() == 1 then
    be:FLGset(118, 0)
    be:FLGset(119, 1)
end
