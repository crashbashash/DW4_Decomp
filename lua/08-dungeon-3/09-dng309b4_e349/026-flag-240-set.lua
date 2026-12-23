-- gbox06.lua
-- Runs when box group 6 (GBOX-06, one box with something in it) is finished and sets flag 240. The stage's start.lua
-- starts this group only while the flag is off, so the opened box does not stand there again.
be:FLGset(240, 1)
