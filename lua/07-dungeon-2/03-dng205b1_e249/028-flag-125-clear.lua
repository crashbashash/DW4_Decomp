-- off_g_dbutton2.lua
-- When one of the two floor buttons used in multiplayer (g_dbutton2) goes off, clears its flag again: 125 for button
-- 0, 126 for button 1. Door 7 opens only when both flags are on.
if be:MDLgetRamNo() == 0 then
    be:FLGset(125, 0)
elseif be:MDLgetRamNo() == 1 then
    be:FLGset(126, 0)
end
