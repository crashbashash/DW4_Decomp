-- off_g_dwbutton2.lua
-- Called by the sequence SQ_SWOF when one of the two g_dwbutton2 buttons goes off: clears its 'on' flag (117 for
-- button 0, 118 for button 1) and sets flag 119 (a button has gone off). Both buttons must be on to open door 10 or
-- 11; hit_g_dwbutton2.lua and start.lua use flag 119 to tell which door, and matg07.lua clears it.
if be:MDLgetRamNo() == 0 then
    be:FLGset(117, 0)
    be:FLGset(119, 1)
elseif be:MDLgetRamNo() == 1 then
    be:FLGset(118, 0)
    be:FLGset(119, 1)
end
