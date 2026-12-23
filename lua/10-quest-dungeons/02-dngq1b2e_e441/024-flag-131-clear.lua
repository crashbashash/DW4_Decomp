-- off_g_dwbutton2.lua
-- Runs when one of the two g_dwbutton2 wall switches goes off (sequence SQ_SWOF), which happens a short time after it
-- was hit alone. Clears its flag, 131 for switch 0 and 132 for switch 1, so that it can be hit anew. Only while both
-- flags are on does hitting them count, which changes the stage timer.
if be:MDLgetRamNo() == 0 then
    be:FLGset(131, 0)
elseif be:MDLgetRamNo() == 1 then
    be:FLGset(132, 0)
end
