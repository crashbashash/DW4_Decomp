-- ded_g_dcellwall.lua
-- Runs when a g_dcellwall dies and remembers which one is gone: flag 119 for wall 0, flag 120 for wall 1. The stage's
-- start script then no longer puts that wall up.
if be:MDLgetRamNo() == 0 then
    be:FLGset(119, 1)
elseif be:MDLgetRamNo() == 1 then
    be:FLGset(120, 1)
end
