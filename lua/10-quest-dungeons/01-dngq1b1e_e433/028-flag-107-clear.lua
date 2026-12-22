-- off_g_dbutton2.lua
-- When one of the three buttons goes off again, clears its flag (107, 108 or 109), so that it no longer counts
-- towards opening door 3, which needs all three on together.
if be:MDLgetRamNo() == 0 then
    be:FLGset(107, 0)
elseif be:MDLgetRamNo() == 1 then
    be:FLGset(108, 0)
elseif be:MDLgetRamNo() == 2 then
    be:FLGset(109, 0)
end
