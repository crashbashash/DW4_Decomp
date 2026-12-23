-- gbox11.lua
-- Runs when box group 11 (GBOX-11, one box with something in it) is finished and sets flag 245. The stage's start.lua
-- starts this group only while the flag is off, so the opened box does not stand there again.
be:FLGset(245, 1)
