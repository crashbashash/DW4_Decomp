-- gbox14.lua
-- Runs when box group 14 is finished: sets flag 139, which keeps this box from standing there again. The stage's
-- start script puts the group up only while the flag is off; nothing else in this stage depends on it.
be:FLGset(139, 1)
